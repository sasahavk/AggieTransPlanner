#include "TransportationPlannerCommandLine.h"
#include "StringDataSink.h"
#include "StringDataSource.h"
#include "FileDataSource.h"
#include "FileDataSink.h"
#include "FileDataFactory.h"
#include "DijkstraTransportationPlanner.h"
#include "TransportationPlanner.h"
#include "TransportationPlannerConfig.h"
#include "CSVBusSystem.h"
#include "OpenStreetMap.h"
#include "DSVReader.h"
#include "FileDataSource.h"
#include "XMLReader.h"
#include <iostream>
#include <memory>

int main(int argc, char const *argv[]){
	std::cout << "TRANS PLANNER MAIN" <<std::endl;
    const std::string OSMFilename = "city.osm";
    const std::string StopFilename = "stops.csv";
    const std::string BusPathFilename = "buspaths.csv";
	const std::string ResultsPath = "./results";

	auto streetMapSrc = std::make_shared<CFileDataSource>(OSMFilename);
	auto streetMapRdr = std::make_shared<CXMLReader>(streetMapSrc);
	auto streetMap = std::make_shared<COpenStreetMap>(streetMapRdr);


	auto stopSrc = std::make_shared<CFileDataSource>(StopFilename);
	auto stopRdr = std::make_shared<CDSVReader>(stopSrc, ",");


	auto routeSrc = std::make_shared<CFileDataSource>(BusPathFilename);
	auto routeRdr = std::make_shared<CDSVReader>(routeSrc, ",");

	auto busSys = std::make_shared<CCSVBusSystem>(stopRdr, routeRdr);

	auto config = std::make_shared<STransportationPlannerConfig>(streetMap, busSys);
	
	auto planner = std::make_shared<CDijkstraTransportationPlanner>(config);

	auto cmdSrc = std::make_shared<CFileDataSource>("/dev/stdin");
	auto outSink = std::make_shared<CFileDataSink>("/dev/stdout");
	auto errSink = std::make_shared<CFileDataSink>("/dev/stderr");
	auto factory = std::make_shared<CFileDataFactory>(ResultsPath);


	auto tpcl = std::make_shared<CTransportationPlannerCommandLine>(cmdSrc, outSink, errSink, factory, planner);
	
	return tpcl->ProcessCommands();
}
