#include "TransportationPlannerCommandLine.h"
#include "StringDataSink.h"
#include "StringDataSource.h"
#include "FileDataSource.h"
#include "FileDataSink.h"
#include "StringDataSink.h"
#include "StringDataSource.h"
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
#include <fstream>
#include <filesystem>

int main(int argc, char const *argv[]){
    const std::string OSMFilename = "./data/city.osm";
    const std::string StopFilename = "./data/stops.csv";
    const std::string BusPathFilename = "./data/routes.csv";
	const std::string ResultsPath = "./results";

	auto streetMapSrc = std::make_shared<CFileDataSource>(OSMFilename);
	auto streetMapRdr = std::make_shared<CXMLReader>(streetMapSrc);
	auto streetMap = std::make_shared<COpenStreetMap>(streetMapRdr);

	auto stopSrc = std::make_shared<CFileDataSource>(StopFilename);
	auto stopRdr = std::make_shared<CDSVReader>(stopSrc, ',');

	auto routeSrc = std::make_shared<CFileDataSource>(BusPathFilename);
	auto routeRdr = std::make_shared<CDSVReader>(routeSrc, ',');
	auto busSys = std::make_shared<CCSVBusSystem>(stopRdr, routeRdr);


	auto config = std::make_shared<STransportationPlannerConfig>(streetMap, busSys);
	auto planner = std::make_shared<CDijkstraTransportationPlanner>(config);
	

	auto cmdSrc = std::make_shared<CStringDataSource>("");
	auto outSink = std::make_shared<CStringDataSink>();
	auto factory = std::make_shared<CFileDataFactory>(ResultsPath);


	auto tpcl = std::make_shared<CTransportationPlannerCommandLine>(cmdSrc, outSink, outSink, factory, planner);

	tpcl->ProcessCommands();
	std::cout << outSink->String();
	bool running = true;

    std::string line;

    while (std::getline(std::cin, line)) {
		cmdSrc = std::make_shared<CStringDataSource>(line + "\n");
        outSink = std::make_shared<CStringDataSink>();
        tpcl = std::make_shared<CTransportationPlannerCommandLine>(cmdSrc, outSink, outSink, factory, planner);

		running = tpcl->ProcessCommands();
		if (!outSink->String().empty()){
			std::cout << outSink->String();
		}
		if (!running){
			break;
		}
    }
	return 0;
}
