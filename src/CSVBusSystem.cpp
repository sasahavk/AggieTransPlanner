#include "BusSystem.h"
#include "CSVBusSystem.h"
#include "DSVReader.h"
#include "StreetMap.h"
#include <map>
#include <vector>
#include <memory>
#include <iostream>

struct CCSVBusSystem::SImplementation{
	std::shared_ptr<CDSVReader> StopSrc;
	std::shared_ptr<CDSVReader> RouteSrc;

	std::vector<std::shared_ptr<CBusSystem::SStop>> Stops;
	std::map<TStopID, std::shared_ptr<CBusSystem::SStop>> StopsMap;

	std::vector<std::shared_ptr<CBusSystem::SRoute>> Routes;
	std::map<std::string, std::shared_ptr<CBusSystem::SRoute>> RoutesMap;

	SImplementation(std::shared_ptr< CDSVReader > stopsrc, std::shared_ptr< CDSVReader > routesrc):StopSrc(stopsrc), RouteSrc(routesrc){
		bool skipFirstStop = true;
		bool skipFirstRoute = true;
		// std::cout << "START" << std::endl;
		while (!StopSrc->End()){
			std::vector<std::string> row;
			if (!StopSrc->ReadRow(row)){
				break;
			};
			if (skipFirstStop){
				skipFirstStop = false;
				continue;
			}
			auto stop = std::make_shared<CCSVBusSystem::SImplementation::SStop>();
			stop->stopID = std::stoul(row.at(0)); 
			stop->nodeID = std::stoul(row.at(1));
			Stops.push_back(stop);
			StopsMap[stop->stopID] = stop;
		}

		// std::cout << "MIDDLE" << std::endl;
		while(!RouteSrc->End()){
			std::vector<std::string> row;
			if (!RouteSrc->ReadRow(row)){
				return;
			};
			if (skipFirstRoute){
				skipFirstRoute = false;
				continue;
			}
			auto name = row.at(0); 

			if (RoutesMap.find(name) != RoutesMap.end()){
				auto route = std::dynamic_pointer_cast<CCSVBusSystem::SImplementation::SRoute>(RoutesMap[name]);
				if (route){
					route->stops.push_back(std::stoul(row.at(1)));
				}
			}else{
				auto route = std::make_shared<CCSVBusSystem::SImplementation::SRoute>();
				route->name = name;
				route->stops.push_back(std::stoul(row.at(1)));
				RoutesMap[name] = route;
				Routes.push_back(route);	
			}
		}
		// std::cout << "END" << std::endl;
	};
	
	struct SStop : public CBusSystem::SStop{
		TStopID stopID;
		CStreetMap::TNodeID nodeID;

		~SStop() override{}

		// Returns the stop id of the stop
		TStopID ID() const noexcept override{
			return stopID;
		}

		// Returns the node id of the bus stop
		CStreetMap::TNodeID NodeID ()const noexcept override{
			return nodeID;
		}
	};

	struct SRoute : public CBusSystem::SRoute{
		std::string name;
		std::vector<TStopID> stops; 

		~SRoute()override{}

		// Returns the name of the route
		std::string Name()const noexcept override{
			return name;
		}
		// Returns the number of stops on the route
		std::size_t StopCount() const noexcept override{
			return stops.size();
		}
		// Returns the stop id specified by the index, returns InvalidStopID if index
		// is greater than or equal to StopCount()
		TStopID GetStopID(std::size_t index) const noexcept override{
			if (index >= StopCount()){
				return InvalidStopID;
			}
			return stops.at(index);
		}
	};
};

CCSVBusSystem::CCSVBusSystem(std::shared_ptr< CDSVReader > stopsrc, std::shared_ptr< CDSVReader > routesrc){
	DImplementation = std::make_unique<CCSVBusSystem::SImplementation>(stopsrc, routesrc);
}

CCSVBusSystem::~CCSVBusSystem() = default;

// Returns the number of stops in the system
std::size_t CCSVBusSystem::StopCount()const noexcept{
	return DImplementation->Stops.size();
}

// Returns the number of routes in the system
std::size_t CCSVBusSystem::RouteCount()const noexcept{
	return DImplementation->Routes.size();
};

// Returns the SStop specified by the index, nullptr is returned if index is
// greater than equal to StopCount()
std::shared_ptr<CBusSystem::SStop> CCSVBusSystem::StopByIndex(std::size_t index)const noexcept{
	if (index >= StopCount()){
		return nullptr;
	}
	return DImplementation->Stops.at(index);
};

// Returns the SStop specified by the stop id, nullptr is returned if id is
// not in the stops
std::shared_ptr<CBusSystem::SStop> CCSVBusSystem::StopByID(TStopID id)const noexcept{
	if (DImplementation->StopsMap.find(id) != DImplementation->StopsMap.end()){
		return DImplementation->StopsMap[id];
	}
	return nullptr;
};

// Returns the SRoute specified by the index, nullptr is returned if index is
// greater than equal to RouteCount()
std::shared_ptr<CBusSystem::SRoute> CCSVBusSystem::RouteByIndex(std::size_t index)const noexcept{
	if (index >= RouteCount()){
		return nullptr;
	}
	return DImplementation->Routes.at(index);
};

// Returns the SRoute specified by the name, nullptr is returned if name is
// not in the routes
std::shared_ptr<CBusSystem::SRoute> CCSVBusSystem::RouteByName(const std::string &name)const noexcept{
	if(DImplementation->RoutesMap.find(name) != DImplementation->RoutesMap.end()){
		return DImplementation->RoutesMap[name];
	}
	return nullptr;
};