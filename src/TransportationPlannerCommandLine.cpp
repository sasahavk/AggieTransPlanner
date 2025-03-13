#include "DataFactory.h"
#include "TransportationPlanner.h"
#include "StringUtils.h"
#include "TransportationPlannerCommandLine.h"
#include "GeographicUtils.h"
#include "DSVReader.h"
#include "StreetMap.h"
#include <memory>
#include <vector>
#include <iostream>
#include <string>
#include <format>
#include <stdexcept>
#include <cmath>
#include <map>
#include <filesystem>
#include <regex>


const std::string ERR_NODE_CMD = "Invalid node command, see help.\n";
const std::string ERR_NODE_PARAM = "Invalid node parameter, see help.\n";
const std::string ERR_SHORT_CMD = "Invalid shortest command, see help.\n";
const std::string ERR_SHORT_PARAM = "Invalid shortest parameter, see help.\n";
const std::string ERR_FAST_CMD = "Invalid fastest command, see help.\n";
const std::string ERR_FAST_PARAM = "Invalid fastest parameter, see help.\n";
const std::string ERR_SAVE = "No valid path to save, see help.\n";
const std::string ERR_PRINT = "No valid path to print, see help.\n";

const size_t BUFF_SIZE = 2048;

std::string FindFileName(const std::string& pattern) {
    std::regex regex(pattern);

    std::filesystem::path dirPath = std::filesystem::current_path();
    for (const auto& entry : std::filesystem::directory_iterator(dirPath)) {
        if (std::filesystem::is_regular_file(entry)) {
            std::string fileName = entry.path().filename().string();
            if (std::regex_match(fileName, regex)) {
				return fileName;
            }
        }
    }
    return "";
}

double ExtractTimeFromFileName(const std::string fileName){
	size_t firstUnderscore = fileName.find('_');
    size_t secondUnderscore = fileName.find('_', firstUnderscore + 1);
    size_t hPos = fileName.find('h', secondUnderscore + 1);
    return std::stod(fileName.substr(secondUnderscore + 1, hPos - (secondUnderscore + 1)));
}

double ExtractDistFromFileName(const std::string fileName){
	size_t firstUnderscore = fileName.find('_');
    size_t secondUnderscore = fileName.find('_', firstUnderscore + 1);
    size_t hPos = fileName.find('m', secondUnderscore + 1);
    return std::stod(fileName.substr(secondUnderscore + 1, hPos - (secondUnderscore + 1)));
}

std::string FormatTime(double time){
	// std::cout << time << std::endl;
	std::string msg;
	int hours = static_cast<int>(time);
	time = time-hours;
	int minutes = static_cast<int>(time*60);
	int seconds = (time*60-minutes)*60;
	// std::cout << hours << " " << minutes << " " << seconds << std::endl;
	if (hours > 0){
		std::string hrMsg = " " + std::to_string(hours) + " hr";
		msg += hrMsg;
	}
	if (minutes > 0){
		std::string minMsg = " " + std::to_string(minutes) + " min";
		msg += minMsg;
	}
	if (seconds > 0){
		std::string secMsg = " " + std::to_string(seconds) + " sec";
		msg += secMsg;
	}

	return msg;
}

// Alternative Split which accounts for any amount of whitespaces
// TODO: Should change StringUtils::Split instead
std::vector<std::string> Split(const std::string& str) {
    std::vector<std::string> words;
    std::stringstream ss(str);
    std::string word;

    while (ss >> word) {
        words.push_back(word);
    }

    return words;
}

struct CTransportationPlannerCommandLine::SImplementation{
	enum class PathType {EMPTY, SHORT, FAST};
	PathType LastPathType;
	bool IsUniquePath;
	std::string PathFileName;
	std::string PathMapName;
	bool HasError;
	bool IsEmpty;
	std::vector<std::vector<char>> helpMsg;
	const std::vector<std::string> helpMsgRaw = {
		"------------------------------------------------------------------------\n",
		"help     Display this help menu\n",
		"exit     Exit the program\n",
		"count    Output the number of nodes in the map\n",
		"node     Syntax \"node [0, count)\" \n",
		"         Will output node ID and Lat/Lon for node\n",
		"fastest  Syntax \"fastest start end\" \n",
		"         Calculates the time for fastest path from start to end\n",
		"shortest Syntax \"shortest start end\" \n",
		"         Calculates the distance for the shortest path from start to end\n",
		"save     Saves the last calculated path to file\n",
		"print    Prints the steps for the last calculated path\n",
	};

	std::shared_ptr<CDataSource> Cmdsrc;
	// std::vector<std::vector<std::string>> Cmd;
	std::shared_ptr<CDataSink> Out;
	std::shared_ptr<CDataSink> Err; 
	std::shared_ptr<CDataFactory> Factory;
	std::shared_ptr<CTransportationPlanner> Planner;

	std::map<std::string, std::pair<std::shared_ptr<CDataSink>, std::shared_ptr<CDataSource>>> Results;

	std::shared_ptr<CDataSink> ResultsSink;
	std::shared_ptr<CDataSource> ResultsSource;



	std::vector<CStreetMap::TNodeID> ShortPath;
	std::vector<CTransportationPlanner::TTripStep> FastPath;

	std::map<CTransportationPlanner::TNodeID, std::shared_ptr<CStreetMap::SNode>> Nodes;

	SImplementation(std::shared_ptr<CDataSource> cmdsrc, std::shared_ptr<CDataSink> outsink, std::shared_ptr<CDataSink> errsink, std::shared_ptr<CDataFactory> results, std::shared_ptr<CTransportationPlanner> planner): Cmdsrc(cmdsrc), Out(outsink), Err(errsink), Factory(results), Planner(planner){
		for (size_t i = 0; i < helpMsgRaw.size(); i++){
			std::vector<char> vec(helpMsgRaw.at(i).begin(), helpMsgRaw.at(i).end());
			helpMsg.push_back(vec);
		}

		LastPathType = SImplementation::PathType::EMPTY;
		IsEmpty = true;
		IsUniquePath = true;
	
	}
	bool WriteError(std::vector<char> vec){
		return Err->Write(vec);
	}
	bool Write(std::vector<char> vec){
		if (IsEmpty){
			IsEmpty = false;
		}
		return Out->Write(vec);
	}
};

// Constructor for the Transportation Planner Command Line
CTransportationPlannerCommandLine::CTransportationPlannerCommandLine(std::shared_ptr<CDataSource> cmdsrc, std::shared_ptr<CDataSink> outsink, std::shared_ptr<CDataSink> errsink, std::shared_ptr<CDataFactory> results, std::shared_ptr<CTransportationPlanner> planner){
	DImplementation = std::make_unique<SImplementation>(cmdsrc, outsink, errsink, results, planner);
};

// Destructor for the Transportation Planner Command Line
CTransportationPlannerCommandLine::~CTransportationPlannerCommandLine() = default;

// Processes the commands input to the
bool CTransportationPlannerCommandLine::ProcessCommands(){
	std::string promptStr = "> ";
	std::vector<char> prompt(promptStr.begin(), promptStr.end());

	bool running = true;
	while (running){
		DImplementation->Write(prompt);

		std::vector<char> cmdLine;
		char c;
		// Read command
		while(DImplementation->Cmdsrc->Get(c)){
			if (c == '\n'){
				break;
			}
			cmdLine.push_back(c);
		}

		// Split into words
		std::vector<std::string> cmd = Split(std::string(cmdLine.begin(), cmdLine.end()));
		if (cmd.empty()){
			continue;
		}
		
		// Process commands
		if (cmd.at(0) == "help"){
			for (size_t i = 0; i < DImplementation->helpMsg.size(); i++){
				DImplementation->Write(DImplementation->helpMsg.at(i));
			}

		}else if(cmd.at(0) == "exit"){
			running = false;
		}else if(cmd.at(0) == "count"){
			auto nodeCount = DImplementation->Planner->NodeCount();
			std::string countMsg = std::to_string(nodeCount)+ " nodes\n";
			std::vector<char> vec(countMsg.begin(), countMsg.end());
			DImplementation->Write(vec);

		}else if(cmd.at(0) == "node"){
			if (cmd.size() != 2){
				std::vector<char>vec(ERR_NODE_CMD.begin(), ERR_NODE_CMD.end());
				DImplementation->WriteError(vec);
				continue;
			}
			try{
				size_t index = std::stoul(cmd.at(1));
				auto node = DImplementation->Planner->SortedNodeByIndex(index);
				if (!node){
					throw std::exception();
				}
	
				auto location = SGeographicUtils::ConvertLLToDMS(node->Location());
				std::string nodeMsg = "Node " + cmd.at(1) + ": id = " + std::to_string(node->ID()) + " is at "+ location + '\n';
				std::vector<char> vec(nodeMsg.begin(), nodeMsg.end());
				DImplementation->Write(vec);

			}catch(const std::exception& e){
				std::vector<char>vec(ERR_NODE_PARAM.begin(), ERR_NODE_PARAM.end());
				DImplementation->WriteError(vec);
			}

		}else if(cmd.at(0) == "fastest"){
			if (cmd.size() != 3){
				std::vector<char>vec(ERR_FAST_CMD.begin(), ERR_FAST_CMD.end());
				DImplementation->WriteError(vec);
				continue;
			}
			try{
				size_t src = std::stoul(cmd.at(1));
				size_t dest = std::stoul(cmd.at(2));

				DImplementation->FastPath = {}; // Reset

				std::string fileNameRegex =cmd.at(1) + "_" + cmd.at(2)+"*hr.csv";
				auto pathFileName = FindFileName(fileNameRegex);
				
				double timeSeconds;
				std::string timeStr;
				
				// Check if path already exists
				if (pathFileName != ""){
					auto fileSrc = DImplementation->Factory->CreateSource(pathFileName);
					std::shared_ptr reader = std::make_shared<CDSVReader>(fileSrc, ',');
					std::vector<std::string> line;
					
					bool isFirstLine = true;
					while(reader->ReadRow(line)){
						if (isFirstLine){
							isFirstLine = false;
							continue;
						}
						CTransportationPlanner::ETransportationMode type;
						if (line.at(0) == "Walk"){
							type = CTransportationPlanner::ETransportationMode::Walk;
						}else if(line.at(0) == "Bike"){
							type = CTransportationPlanner::ETransportationMode::Bike;
						}else if(line.at(0) == "Bus"){
							type = CTransportationPlanner::ETransportationMode::Bus;
						}

						CTransportationPlanner::TTripStep step;
						step.first = type;
						step.second = std::stoul(line.at(1));
						DImplementation->FastPath.push_back(step);
					}
					timeSeconds = ExtractTimeFromFileName(pathFileName);
					DImplementation->IsUniquePath = false;

				}else{
					timeSeconds = DImplementation->Planner->FindFastestPath(src, dest, DImplementation->FastPath);
					// Path not found
					if (timeSeconds == CPathRouter::NoPathExists || timeSeconds < 0){
						throw std::exception();
						continue;
					}
					DImplementation->IsUniquePath = true;
					std::string timeStr = std::to_string(timeSeconds);
					pathFileName = cmd.at(1)+"_"+cmd.at(2)+"_"+timeStr+"hr.csv";
				}

				// std::cout << timeSeconds << std::endl;
				std::string fastMsg = "Fastest path takes" + FormatTime(timeSeconds) + ".\n";
				std::vector<char> vec(fastMsg.begin(), fastMsg.end());
				DImplementation->Write(vec);

				// Save path and file name
				DImplementation->PathFileName = pathFileName;
				DImplementation->PathMapName = cmd.at(1)+"_"+cmd.at(2)+"hr.csv";
				DImplementation->LastPathType = SImplementation::PathType::FAST;
			}catch(const std::exception& e){
				// Invalid paremeters
				std::vector<char>vec(ERR_FAST_PARAM.begin(), ERR_FAST_PARAM.end());
				DImplementation->WriteError(vec);
			}
		}else if(cmd.at(0) == "shortest"){
			if (cmd.size() != 3){
				std::vector<char>vec(ERR_SHORT_CMD.begin(), ERR_SHORT_CMD.end());
				DImplementation->WriteError(vec);
				continue;
			}
			try{
				size_t src = std::stoul(cmd.at(1));
				size_t dest = std::stoul(cmd.at(2));
				
				DImplementation->ShortPath = {}; // Reset

				std::string fileNameRegex =cmd.at(1) + "_" + cmd.at(2)+"*mi.csv";
				auto pathFileName = FindFileName(fileNameRegex);
				
				double pathDist;

				if (pathFileName != ""){
					auto fileSrc = DImplementation->Factory->CreateSource(pathFileName);
					std::shared_ptr reader = std::make_shared<CDSVReader>(fileSrc, ',');
					std::vector<std::string> line;
					
					bool isFirstLine = true;
					while(reader->ReadRow(line)){
						if (isFirstLine){
							isFirstLine = false;
							continue;
						}

						DImplementation->ShortPath.push_back(std::stoul(line.at(0)));
					}
					pathDist = ExtractDistFromFileName(pathFileName);
					DImplementation->IsUniquePath = false;

				}else{
					pathDist = DImplementation->Planner->FindShortestPath(src, dest, DImplementation->ShortPath);
	
					// Path not found
					if (pathDist == CPathRouter::NoPathExists){
						throw std::exception();
						continue;
					}
					pathFileName =  cmd.at(1)+"_"+cmd.at(2)+"_"+std::to_string(pathDist)+"mi.csv";
					DImplementation->IsUniquePath = true;
				}

				std::stringstream ss;
				ss << std::fixed << std::setprecision(1) << pathDist;

				std::string shortMsg = "Shortest path is " + ss.str() + " mi.\n";
				std::vector<char> vec(shortMsg.begin(), shortMsg.end());
				DImplementation->Out->Write(vec);
				
				// Save path and file name
				DImplementation->PathFileName = pathFileName;
				DImplementation->PathMapName = cmd.at(1)+"_"+cmd.at(2)+"mi.csv";
				DImplementation->LastPathType = SImplementation::PathType::SHORT;

			}catch(const std::exception& e){
				// std::cout << "SHORT PARAM ERROR" <<std::endl;
				// Invaldi paremeters
				std::vector<char>vec(ERR_SHORT_PARAM.begin(), ERR_SHORT_PARAM.end());
				DImplementation->WriteError(vec);
			}
		}else if(cmd.at(0) == "save"){
			if (DImplementation->LastPathType == SImplementation::PathType::EMPTY){
				std::vector<char>vec(ERR_SAVE.begin(), ERR_SAVE.end());
				DImplementation->WriteError(vec);
				continue;
			}

			// If path is new
			if (DImplementation->IsUniquePath){
				auto sink = DImplementation->Factory->CreateSink(DImplementation->PathFileName);
				switch(DImplementation->LastPathType){
					case SImplementation::PathType::FAST:{
						std::string fastFileFirst = "mode,node_id";
						std::vector<char> vec(fastFileFirst.begin(), fastFileFirst.end());
						sink->Write(vec);
						for (size_t i = 0; i < DImplementation->FastPath.size(); i++){
							sink->Put('\n');
							std::string edgeType;
							switch (DImplementation->FastPath.at(i).first){
								case CTransportationPlanner::ETransportationMode::Walk:{
									edgeType = "Walk";
									break;
								}case CTransportationPlanner::ETransportationMode::Bike:{
									edgeType = "Bike";
									break;
								}case CTransportationPlanner::ETransportationMode::Bus:{
									edgeType = "Bus";
								}
							}
							std::string fileLine = edgeType + "," + std::to_string(DImplementation->FastPath.at(i).second);
							std::vector<char> vec(fileLine.begin(), fileLine.end());
							sink->Write(vec);
						}
						break;
					}case SImplementation::PathType::SHORT:{
						std::string shortFileFirst = "node_id";
						std::vector<char> vec(shortFileFirst.begin(), shortFileFirst.end());
						sink->Write(vec);
						
						for (size_t i = 0; i < DImplementation->ShortPath.size(); i++){
							sink->Put('\n');
							std::string fileLine = std::to_string(DImplementation->ShortPath.at(i));
							std::vector<char> vec(fileLine.begin(), fileLine.end());
							sink->Write(vec);
						}
						break;
					}case SImplementation::PathType::EMPTY:{
						continue;
					}
	
				}
				DImplementation->IsUniquePath = false;
			}
			
			std::string savedMsg = "Path saved to <results>/"+DImplementation->PathFileName +"\n";
			std::vector<char> vec(savedMsg.begin(), savedMsg.end());
			DImplementation->Write(vec);

		}else if(cmd.at(0) == "print"){
			if (DImplementation->LastPathType == SImplementation::PathType::EMPTY){
				std::vector<char>vec(ERR_PRINT.begin(), ERR_PRINT.end());
				DImplementation->WriteError(vec);
			}
			// TODO: EXTRA CREDIT: print path 
		}else{
			if (cmd.size() > 0){
				std::string unknownMsg = "Unknown command \""+cmd.at(0)+"\" type help for help.\n";
				std::vector<char> vec(unknownMsg.begin(), unknownMsg.end());
				DImplementation->WriteError(vec);
			}
			
		}
	}
	return !DImplementation->IsEmpty;
};


