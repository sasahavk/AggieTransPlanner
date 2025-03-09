#include "DataFactory.h"
#include "TransportationPlanner.h"
#include <memory>
#include <vector>
#include "TransportationPlannerCommandLine.h"

struct CTransportationPlannerCommandLine::SImplementation{
	SImplementation(std::shared_ptr<CDataSource> cmdsrc, std::shared_ptr<CDataSink> outsink, std::shared_ptr<CDataSink> errsink, std::shared_ptr<CDataFactory> results, std::shared_ptr<CTransportationPlanner> planner){

	}
};

// Constructor for the Transportation Planner Command Line
CTransportationPlannerCommandLine::CTransportationPlannerCommandLine(std::shared_ptr<CDataSource> cmdsrc, std::shared_ptr<CDataSink> outsink, std::shared_ptr<CDataSink> errsink, std::shared_ptr<CDataFactory> results, std::shared_ptr<CTransportationPlanner> planner){

};

// Destructor for the Transportation Planner Command Line
CTransportationPlannerCommandLine::~CTransportationPlannerCommandLine() = default;

// Processes the commands input to the
bool CTransportationPlannerCommandLine::ProcessCommands(){
	return false;
};