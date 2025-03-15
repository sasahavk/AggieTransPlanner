#include "TransportationPlanner.h"
#include "DijkstraTransportationPlanner.h"
#include "StreetMap.h"
#include "DijkstraPathRouter.h"
#include "PathRouter.h"
#include "BusSystemIndexer.h"
#include "BusSystem.h"
#include "GeographicUtils.h"
#include "StringUtils.h"

#include <memory>
#include <cmath>
#include <map>
#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_map>

struct CDijkstraTransportationPlanner::SImplementation{
	enum class EdgeType {WALK, WALK_BIKE, WALK_BUS, WALK_BIKE_BUS, WALK_ONLY, BUS};

	std::shared_ptr<CTransportationPlanner::SConfiguration> Cfg;

	std::shared_ptr<CBusSystemIndexer> BusIndexer;
	std::unordered_map<TNodeID, CPathRouter::TVertexID> NodeMap; 
	std::vector<TNodeID> Nodes; 
	std::unordered_map<TNodeID, std::unordered_map<TNodeID, std::tuple<EdgeType, double, double>>> Edges;

	std::shared_ptr<CDijkstraPathRouter> PRout;
	std::shared_ptr<CDijkstraPathRouter> BikePRout;
	std::shared_ptr<CDijkstraPathRouter> BusPRout;



	SImplementation(std::shared_ptr<CTransportationPlanner::SConfiguration> config):Cfg(config){
		PRout = std::make_shared<CDijkstraPathRouter>();
		BikePRout = std::make_shared<CDijkstraPathRouter>();
		BusPRout = std::make_shared<CDijkstraPathRouter>();
		
		auto nodeCount = Cfg->StreetMap()->NodeCount();
		Nodes.reserve(nodeCount);
		

		// TODO: Could/should use BUS INDEXER
		// Add nodes
		std::unordered_set<TNodeID> uniqueNodes;
		for (size_t i = 0; i < nodeCount; i++){
			auto nodeID = Cfg->StreetMap()->NodeByIndex(i)->ID();
			if (uniqueNodes.insert(nodeID).second){
				Nodes.push_back(nodeID);
			}
		}
		
		std::sort(Nodes.begin(), Nodes.end());
		if (Nodes.size() != nodeCount) {
			std::cerr << "Warning: Nodes.size() (" << Nodes.size() << ") != NodeCount() (" << nodeCount << ")\n";
		}

		NodeMap.reserve(Nodes.size());
		// Add vertex for each node
		for (size_t i = 0 ; i < Nodes.size(); i++){
			auto nodeID = Nodes.at(i);
			NodeMap[nodeID] = PRout->AddVertex(nodeID);;
			BikePRout->AddVertex(nodeID);
			BusPRout->AddVertex(nodeID);
		}
	
		bool noBicycle = false;
		bool isBidir = false;
		// Add edges

		for (size_t i = 0; i < Cfg->StreetMap()->WayCount(); i++){
			auto way = Cfg->StreetMap()->WayByIndex(i);
			auto speedLimit = Cfg->DefaultSpeedLimit();

			if (way->HasAttribute("maxspeed")){
				auto speedAtr = StringUtils::Split(way->GetAttribute("maxspeed"));
				auto maxSpeed = std::stod(speedAtr.at(0));
				if (maxSpeed < speedLimit){
					speedLimit = maxSpeed;
				}
			}

			noBicycle = way->HasAttribute("bicycle") && way->GetAttribute("bicycle") == "no";
			isBidir = way->GetAttribute("oneway") != "yes";
			
			// Get SOURCE node info
			auto srcID = way->GetNodeID(0);
			auto srcLoc = Cfg->StreetMap()->NodeByID(srcID)->Location();

			for (size_t j = 1; j < way->NodeCount(); j++){
				// Get DESTINATION node info
				auto destID = way->GetNodeID(j);
				auto destLoc = Cfg->StreetMap()->NodeByID(destID)->Location();
				
				auto weight = SGeographicUtils::HaversineDistanceInMiles(srcLoc, destLoc);
				// Keep track of one way edges for BusIndexer
				if (isBidir){

					if (Edges.find(srcID) != Edges.end()){
						if (noBicycle){
							Edges[srcID][destID] = {EdgeType::WALK, weight, speedLimit};
						}else{
							Edges[srcID][destID] = {EdgeType::WALK_BIKE, weight, speedLimit};
						}
					}else{
						Edges[srcID] = {};
						if (noBicycle){
							Edges[srcID][destID] = {EdgeType::WALK, weight, speedLimit};
						}else{
							Edges[srcID][destID] = {EdgeType::WALK_BIKE,weight, speedLimit};
						}
					}

					if (Edges.find(destID) != Edges.end()){
						if (noBicycle){
							Edges[destID][srcID] = {EdgeType::WALK, weight, speedLimit};
						}else{
							Edges[destID][srcID] = {EdgeType::WALK_BIKE, weight, speedLimit};
						}
					}else{
						Edges[destID] = {};
						if (noBicycle){
							Edges[destID][srcID] = {EdgeType::WALK, weight,speedLimit};
						}else{
							Edges[destID][srcID] = {EdgeType::WALK_BIKE, weight, speedLimit};
						}
					}
				}else{
					if (Edges.find(srcID) != Edges.end()){
						if (noBicycle){
							Edges[srcID][destID] = {EdgeType::WALK, weight, speedLimit};
						}else{
							Edges[srcID][destID] = {EdgeType::WALK_BIKE, weight, speedLimit};
						}
					}else{
						Edges[srcID] = {};
						if (noBicycle){
							Edges[srcID][destID] = {EdgeType::WALK, weight, speedLimit};
						}else{
							Edges[srcID][destID] = {EdgeType::WALK_BIKE, weight, speedLimit};
						}
					}

					// Add both directions for walk
					if (Edges.find(destID) != Edges.end()){
						Edges[destID][srcID] = {EdgeType::WALK_ONLY, weight, speedLimit};
					}else{
						Edges[destID] = {};
						Edges[destID][srcID] = {EdgeType::WALK_ONLY, weight, speedLimit};
					}
				}

				// Edges for SHORTEST path

				PRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), weight, isBidir);

				// For next EDGE
				srcID = destID;
				srcLoc = destLoc;
			}
		}

		// Cfg->BusSystem()->RouteCount()
		for (size_t i = 0; i < Cfg->BusSystem()->RouteCount(); i++){
			auto route = Cfg->BusSystem()->RouteByIndex(i);

			
			auto srcStop = Cfg->BusSystem()->StopByID(route->GetStopID(0));

			auto srcNode = Cfg->StreetMap()->NodeByID(srcStop->NodeID());
			auto srcID = srcStop->NodeID();
			auto srcLoc = srcNode->Location();

			for (size_t j = 1; j < route->StopCount();j++){

				// Get DESTINATION node info
				auto destStop= Cfg->BusSystem()->StopByID(route->GetStopID(j));
				auto destNode = Cfg->StreetMap()->NodeByID(destStop->NodeID());
				auto destID = destStop->NodeID();
				auto destLoc = destNode->Location();
			
				auto weight = SGeographicUtils::HaversineDistanceInMiles(srcLoc, destLoc);
				auto src = Edges.at(srcID);

				if (src.find(destID) != src.end()){
					auto dest = src.at(destID);
					if (std::get<0>(dest)== EdgeType::WALK || std::get<0>(dest)== EdgeType::WALK_ONLY){
						std::get<0>(Edges.at(srcID).at(destID)) = EdgeType::WALK_BUS;
					}else if (std::get<0>(dest) == EdgeType::WALK_BIKE){
						std::get<0>(Edges.at(srcID).at(destID)) = EdgeType::WALK_BIKE_BUS;
					}
				}else{
					Edges[srcID][destID] = {EdgeType::BUS, weight, Cfg->DefaultSpeedLimit()};
				}

				srcID = destID;
				srcLoc = destLoc;
			}
		}

		// Add Edges
		for (auto [srcID, destMap]:Edges){
			for (auto [destID, edgeInfo]:destMap){
				if (std::get<0>(edgeInfo) == EdgeType::WALK || std::get<0>(edgeInfo) == EdgeType::WALK_ONLY){
					BikePRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->WalkSpeed(), false);
					BusPRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->WalkSpeed(), false);
				}else if(std::get<0>(edgeInfo)  == EdgeType::WALK_BIKE){
					BikePRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->BikeSpeed(), false);
					BusPRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->WalkSpeed(), false);

				}else if(std::get<0>(edgeInfo) == EdgeType::WALK_BUS){
					BikePRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->WalkSpeed(), false);
					BusPRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->DefaultSpeedLimit(), false);

				}else if(std::get<0>(edgeInfo) == EdgeType::WALK_BIKE_BUS){
					BikePRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->BikeSpeed(), false);
					BusPRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->DefaultSpeedLimit(), false);
				}else if(std::get<0>(edgeInfo) == EdgeType::BUS){
					BusPRout->AddEdge(NodeMap.at(srcID), NodeMap.at(destID), std::get<1>(edgeInfo)/Cfg->DefaultSpeedLimit(), false);
				}
			}
		}
	}
};

// CDijkstraTransportationPlanner member functions
// Constructor for the Dijkstra Transportation Planner
CDijkstraTransportationPlanner::CDijkstraTransportationPlanner(std::shared_ptr<SConfiguration> config){
	DImplementation = std::make_unique<CDijkstraTransportationPlanner::SImplementation>(config);
};

// Destructor for the Dijkstra Transportation Planner
CDijkstraTransportationPlanner::~CDijkstraTransportationPlanner() = default;

// Returns the number of nodes in the street map
std::size_t CDijkstraTransportationPlanner::NodeCount() const noexcept{
	return DImplementation->Cfg->StreetMap()->NodeCount();
};

// Returns the street map node specified by index if index is less than the
// NodeCount(). nullptr is returned if index is greater than or equal to
// NodeCount(). The nodes are sorted by Node ID.
std::shared_ptr<CStreetMap::SNode> CDijkstraTransportationPlanner::SortedNodeByIndex(std::size_t index) const noexcept{
	// std::cout << "SORTED NODE BY INDEX" <<std::endl;
	if (index >= DImplementation->Nodes.size()){
		return nullptr;
	}
	return DImplementation->Cfg->StreetMap()->NodeByID(DImplementation->Nodes[index]);
};

// Returns the distance in miles between the src and dest nodes of the
// shortest path if one exists. NoPathExists is returned if no path exists.
// The nodes of the shortest path are filled in the path parameter.
double CDijkstraTransportationPlanner::FindShortestPath(TNodeID src, TNodeID dest, std::vector< TNodeID > &path){
	// Invalid source
	if (DImplementation->NodeMap.find(src) == DImplementation->NodeMap.end()){
		return DImplementation->PRout->NoPathExists;
	}
	// Invalid destination
	if (DImplementation->NodeMap.find(dest) == DImplementation->NodeMap.end()){
		return DImplementation->PRout->NoPathExists;
	}

	std::vector<TNodeID> vertexPath;
	auto distance = DImplementation->PRout->FindShortestPath(DImplementation->NodeMap[src], DImplementation->NodeMap[dest], vertexPath);
	if (distance == CPathRouter::NoPathExists){
		path.clear();
		return distance;
	}
	path.reserve(vertexPath.size());
	for (size_t i = 0; i < vertexPath.size(); i++){
		path.push_back(DImplementation->Nodes[vertexPath[i]]);
	}

	return distance;
};

// Returns the time in hours for the fastest path between the src and dest
// nodes of the if one exists. NoPathExists is returned if no path exists.
// The transportation mode and nodes of the fastest path are filled in the
// path parameter.
double CDijkstraTransportationPlanner::FindFastestPath(TNodeID src, TNodeID dest, std::vector< TTripStep > &path){
	if (DImplementation->NodeMap.find(src) == DImplementation->NodeMap.end()){
		path.clear();
		return CPathRouter::NoPathExists;
	}
	if (DImplementation->NodeMap.find(dest) == DImplementation->NodeMap.end()){
		path.clear();
		return CPathRouter::NoPathExists;
	}
	if (src == dest){
		path.clear();
		return 0;
	}
	auto srcVertexID = DImplementation->NodeMap.at(src);
	auto destVertexID = DImplementation->NodeMap.at(dest);
	
	std::vector<TNodeID> bikePath;
	auto bikeTime = DImplementation->BikePRout->FindShortestPath(srcVertexID, destVertexID, bikePath);
	std::vector<TTripStep> bikePathTripStep;
	
	if (bikePath.size() > 0){
		bikePathTripStep.reserve(bikePath.size());
		for (size_t i = 0; i < bikePath.size()-1; i++){
			auto srcNodeID = DImplementation->Nodes.at(bikePath.at(i));
			auto srcEdge = DImplementation->Edges.at(srcNodeID);
	
			
			auto destNodeID = DImplementation->Nodes.at(bikePath.at(i+1));
			auto edge = srcEdge.at(destNodeID);
			
			if (std::get<0>(edge) == SImplementation::EdgeType::WALK || std::get<0>(edge) == SImplementation::EdgeType::WALK_BUS || std::get<0>(edge) == SImplementation::EdgeType::WALK_ONLY){
				if (i == 0){
					bikePathTripStep.push_back({ETransportationMode::Walk, srcNodeID});
				}
				bikePathTripStep.push_back({ETransportationMode::Walk, destNodeID});
			}else if(std::get<0>(edge) == SImplementation::EdgeType::WALK_BIKE || std::get<0>(edge) == SImplementation::EdgeType::WALK_BIKE_BUS){
				if (i == 0){
					bikePathTripStep.push_back({ETransportationMode::Bike, srcNodeID});
				}
				bikePathTripStep.push_back({ETransportationMode::Bike, destNodeID});
			}else{
				// TODO: INVALID
				continue;
			}
		}
	}


	std::vector< TNodeID > busPath;
	auto busTime = DImplementation->BusPRout->FindShortestPath(srcVertexID, destVertexID, busPath);

	double adjustedBusTime = 0;

	std::vector<TTripStep> busPathTripStep;
	

	if (busPath.size() > 0){
		busPathTripStep.reserve(busPath.size());
		bool previousWasBus = false;
		double previousSpeed = 0.0;
		double partBusDist = 0.0;
		for (size_t i = 0; i < busPath.size()-1; i++){
			auto srcNodeID = DImplementation->Nodes.at(busPath.at(i));
			auto srcEdge = DImplementation->Edges.at(srcNodeID);
	
			if (i == 0){
				busPathTripStep.push_back({ETransportationMode::Walk, srcNodeID});
			}
	
			auto destNodeID = DImplementation->Nodes.at(busPath.at(i+1));
			auto edge = srcEdge.at(destNodeID);
	
			if (std::get<0>(edge) == SImplementation::EdgeType::WALK || std::get<0>(edge) == SImplementation::EdgeType::WALK_BIKE || std::get<0>(edge) == SImplementation::EdgeType::WALK_ONLY){
		
				if (previousWasBus){
					if (partBusDist !=0 && previousSpeed != 0){
						adjustedBusTime += (partBusDist/previousSpeed);
					}
					previousSpeed = 0;
					previousWasBus = false;
					partBusDist = 0;
				}

				busPathTripStep.push_back({ETransportationMode::Walk, destNodeID});
				adjustedBusTime += std::get<1>(edge)/DImplementation->Cfg->WalkSpeed();
			}else if(std::get<0>(edge) == SImplementation::EdgeType::WALK_BUS || std::get<0>(edge) == SImplementation::EdgeType::WALK_BIKE_BUS || std::get<0>(edge) == SImplementation::EdgeType::BUS){
				if (previousWasBus && previousSpeed == std::get<2>(edge)){
					partBusDist += std::get<1>(edge);
				}else if (previousWasBus){
					if (partBusDist !=0 && previousSpeed != 0){
						adjustedBusTime += (partBusDist/previousSpeed);
	
					}
					partBusDist = std::get<1>(edge);
					previousSpeed = std::get<2>(edge);
				}else{
					partBusDist = std::get<1>(edge);
					previousSpeed = std::get<2>(edge);
				}
				previousWasBus = true;
	
				adjustedBusTime += DImplementation->Cfg->BusStopTime()/3600.0;
				busPathTripStep.push_back({ETransportationMode::Bus, destNodeID});
			}else{
	
				// TODO: INVALID
				continue;
			}
		}
		if (previousWasBus && partBusDist !=0 && previousSpeed != 0){
			adjustedBusTime += (partBusDist/previousSpeed);
		}
	
	
		busTime = adjustedBusTime;
	}

	if(bikeTime == CPathRouter::NoPathExists){
		if (busTime == CPathRouter::NoPathExists){
			return CPathRouter::NoPathExists;
		}
		path = busPathTripStep;
		return busTime;
	}else if (busTime == CPathRouter::NoPathExists){
		path = bikePathTripStep;
		return bikeTime;
	}else{
		if (busTime < bikeTime){
			path = busPathTripStep;
			return busTime;
		}else{
			path = bikePathTripStep;
			return bikeTime;
		}
	}

	return 0;
};

// Returns true if the path description is created. Takes the trip steps path
// and converts it into a human readable set of steps.
bool CDijkstraTransportationPlanner::GetPathDescription(const std::vector< TTripStep > &path, std::vector< std::string > &desc) const{
	return false;
};
