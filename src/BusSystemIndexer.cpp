#include "BusSystem.h"
#include "StreetMap.h"
#include "BusSystemIndexer.h"
#include <memory>
#include <vector>
#include <algorithm>
#include <map>
#include <iostream>

struct CBusSystemIndexer::SImplementation{
	std::shared_ptr<CBusSystem> BusSystem;

	std::map<CStreetMap::TNodeID, std::shared_ptr<CBusSystem::SStop>> StopsMap;
	std::vector<std::shared_ptr<CBusSystem::SStop>> Stops;

	std::vector<std::pair<std::shared_ptr<CBusSystem::SRoute>, std::map<CStreetMap::TNodeID, bool>>> Routes;

	SImplementation(std::shared_ptr<CBusSystem> bussystem):BusSystem(bussystem){
		// Copy all Stops
		for (size_t i = 0; i < BusSystem->StopCount(); i++){
			auto stop = BusSystem->StopByIndex(i);
			StopsMap[stop->NodeID()] = stop;
			Stops.push_back(stop);
			// std::cout << i << " STOP ADDED" << std::endl;
		}
		// Sort Stops
		std::sort(Stops.begin(), Stops.end(), [](const std::shared_ptr<CBusSystem::SStop> &a,const  std::shared_ptr<CBusSystem::SStop> &b){
			return a->ID() < b->ID();
		}); 
	
		// Copy all Routes
		for (size_t i = 0; i < BusSystem->RouteCount(); i++){
			auto route = BusSystem->RouteByIndex(i);
			std::map<CBusSystem::TStopID, bool> routeStopMap;
			
			// Map all route stops
			for (size_t j = 0; j < route->StopCount(); j++){
				auto stopID = route->GetStopID(j);
				routeStopMap[BusSystem->StopByID(stopID)->NodeID()] = true;
			}
			Routes.push_back(std::pair(route, routeStopMap));
		}
		// Sort Routes 
		std::sort(Routes.begin(), Routes.end(), [](const std::pair<std::shared_ptr<CBusSystem::SRoute>, std::map<CStreetMap::TNodeID, bool>> &a, const std::pair<std::shared_ptr<CBusSystem::SRoute>, std::map<CStreetMap::TNodeID, bool>> &b){
			return a.first->Name() < b.first->Name();
		});
	};

};

// Constructor for the Bus System Indexer
CBusSystemIndexer::CBusSystemIndexer(std::shared_ptr<CBusSystem> bussystem){
	DImplementation = std::make_unique<CBusSystemIndexer::SImplementation>(bussystem);
};

// Destructor for the Bus System Indexer
CBusSystemIndexer::~CBusSystemIndexer() = default;

// Returns the number of stops in the CBusSystem being indexed
std::size_t CBusSystemIndexer::StopCount() const noexcept{
	return DImplementation->BusSystem->StopCount();
};

// Returns the number of routes in the CBusSystem being indexed
std::size_t CBusSystemIndexer::RouteCount() const noexcept{
	return DImplementation->BusSystem->RouteCount();
};

// Returns the SStop specified by the index where the stops are sorted by
// their ID, nullptr is returned if index is greater than equal to
// StopCount()
std::shared_ptr<CBusSystem::SStop> CBusSystemIndexer::SortedStopByIndex(std::size_t index) const noexcept{
	if (index >= StopCount()){
		return nullptr;
	}
	return DImplementation->Stops.at(index);
};

// Returns the SRoute specified by the index where the routes are sorted by
// their Name, nullptr is returned if index is greater than equal to
// RouteCount()
std::shared_ptr<CBusSystem::SRoute> CBusSystemIndexer::SortedRouteByIndex(std::size_t index) const noexcept{
	if (index >= RouteCount()){
		return nullptr;
	}
	return DImplementation->Routes.at(index).first;
};

// Returns the SStop associated with the specified node ID, nullptr is
// returned if no SStop associated with the node ID exists
std::shared_ptr<CBusSystem::SStop> CBusSystemIndexer::StopByNodeID(TNodeID id) const noexcept{
	if (DImplementation->StopsMap.find(id) != DImplementation->StopsMap.end()){
		return DImplementation->StopsMap.at(id);
	}
	return nullptr;
};

// Returns true if at least one route exists between the stops at the src and
// dest node IDs. All routes that have a route segment between the stops at
// the src and dest nodes will be placed in routes unordered set.
bool CBusSystemIndexer::RoutesByNodeIDs(TNodeID src, TNodeID dest, std::unordered_set<std::shared_ptr<SRoute> > &routes) const noexcept{
	bool hasRoute = false;
	for (auto r: DImplementation->Routes){
		if (r.second.find(src) != r.second.end() && r.second.find(dest) != r.second.end()){
			routes.insert(r.first);
			hasRoute = true;
		}
	}
	return hasRoute;
};

// Returns true if at least one route exists between the stops at the src and
// dest node IDs.
bool CBusSystemIndexer::RouteBetweenNodeIDs(TNodeID src, TNodeID dest) const noexcept{
	for (auto r: DImplementation->Routes){
		if (r.second.find(src) != r.second.end() && r.second.find(dest) != r.second.end()){
			return true;
		}
	}
	return false;
};