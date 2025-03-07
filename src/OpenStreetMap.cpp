
#include "XMLReader.h"
#include "XMLEntity.h"
#include "StreetMap.h"
#include "OpenStreetMap.h"
#include <map>
#include <vector>
#include <memory>
#include <expat.h>
#include <iostream>

void logWarning(std::string msg){
	std::cerr << "WARNING: " <<msg << std::endl;
}

struct COpenStreetMap::SImplementation{
	std::shared_ptr<CXMLReader> Source;

	std::vector<std::shared_ptr<CStreetMap::SNode>> Nodes;
	std::map<TNodeID, std::shared_ptr<CStreetMap::SNode>> NodesMap;

	std::vector<std::shared_ptr<CStreetMap::SWay>> Ways;
	std::map<TNodeID, std::shared_ptr<CStreetMap::SWay>> WaysMap;

	SImplementation(std::shared_ptr<CXMLReader> src):Source(src){
		bool NodeEndPending = false;
		bool WayEndPending = false;

		Nodes = {};
		NodesMap = {};
		Ways = {};
		WaysMap = {};
		std::shared_ptr<SNode> currentNode;
		std::shared_ptr<SWay> currentWay;

		// std::cout << "BEFORE LOOP" <<std::endl;
		while (!Source->End()){
			// std::cout << "  LOOP" <<std::endl;
			SXMLEntity entity;
			if (!Source->ReadEntity(entity)){
				break;
			};

			if (NodeEndPending){
				// std::cout << " NODE END PENDING" << std::endl;
				if (entity.DNameData == "node"){
					if (entity.DType == SXMLEntity::EType::EndElement){
						// std::cout << "  END ELEMENT" << std::endl;
						Nodes.push_back(currentNode);
						NodesMap[currentNode->id] = currentNode;
						// currentNode = {};
						currentNode = nullptr;
						NodeEndPending = false;
					}else{
						throw std::runtime_error("Invalid entity type for 'node': Only 'end' acceptable");
					}

				}else{
					if (entity.DNameData == "tag"){
						auto key = entity.AttributeValue("k");
						if (key == ""){
							logWarning("tag: Missing key('k') value");
							continue;
						}
						auto val = entity.AttributeValue("v");
						if (val == ""){
							logWarning("tag: Missing value('v') value");
							continue;
						}

						if (currentNode->atrMap.find(key) != currentNode->atrMap.end()){
							logWarning("tag: Key already exists");
							continue;
						}else{
							currentNode->atrMap[key] = val;
							currentNode->atr.push_back({key,val});
						}

					}else{
						throw std::runtime_error("Invalid nested element: " + entity.DNameData);
					}

				}

			}else if (WayEndPending){
				// std::cout << " WAY END PENDING" << std::endl;
				if (entity.DNameData == "way"){
					if (entity.DType == SXMLEntity::EType::EndElement){
						Ways.push_back(currentWay);
						WaysMap[currentWay->id] = currentWay;
						currentWay = {};
						WayEndPending = false;
					}else{
						throw std::runtime_error("Invalid element type for 'way'");
					}

				}else{
					if (entity.DNameData == "nd"){
						auto ref = entity.AttributeValue("ref");
						if (ref == ""){
							logWarning("Missing 'ref' value");
						}else{
							currentWay->nodes.push_back(std::stod(ref));
						}
						
					}else if (entity.DNameData == "tag"){
						auto key = entity.AttributeValue("k");
						if (key == ""){
							logWarning("tag: Missing key('k') value");
							continue;
						}
						auto val = entity.AttributeValue("v");
						if (val == ""){
							logWarning("tag: Missing value('v') value");
							continue;
						}

						if (currentWay->atrMap.find(key)!= currentWay->atrMap.end()){
							logWarning("tag: Attribute already exists: "+key);
						}else{
							currentWay->atrMap[key] = val;
							currentWay->atr.push_back({key,val});
						}
					}else{
						throw std::runtime_error("Invalid nested element: " + entity.DNameData);
					}

				}
			}else{
				// std::cout << " NOTHING PENDING" << std::endl;
				if (entity.DNameData == "node"){
					if (entity.DType == SXMLEntity::EType::StartElement){
						// std::cout << "  START ELEMENT" << std::endl;
						std::string id =  entity.AttributeValue("id");
						std::string lat = entity.AttributeValue("lat");
						std::string lon = entity.AttributeValue("lon");

						if (id == "" || lat == "" || lon == ""){
							logWarning("Invalid id: "+id+" lat: "+lat+" lon: "+lon);
						}else{
							NodeEndPending = true;
							currentNode = std::make_shared<SNode>();

							currentNode->id = std::stoi(id);
							currentNode->loc = {std::stod(lat), std::stod(lon)};
						}

					}else if(entity.DType == SXMLEntity::EType::CompleteElement){
						// std::cout << "  COMPLETE ELEMENT" << std::endl;
						std::string id =  entity.AttributeValue("id");
						std::string lat = entity.AttributeValue("lat");
						std::string lon = entity.AttributeValue("lon");

						if (id == "" || lat == "" || lon == ""){
							logWarning("Invalid id: "+id+" lat: "+lat+" lon: "+lon);
						}else{
							currentNode = std::make_shared<SNode>();
							currentNode->id = std::stoi(id);
							currentNode->loc = {std::stod(lat), std::stod(lon)};
							Nodes.push_back(currentNode);
							NodesMap[currentNode->id] = currentNode;
							currentNode = nullptr;
						}
					}else{
						throw std::runtime_error("Invalid entity type: node.end");
					}
				}else if (entity.DNameData == "way"){
					if (entity.DType == SXMLEntity::EType::StartElement){
						currentWay = std::make_shared<SWay>();
						WayEndPending = true;

						std::string id =  entity.AttributeValue("id");
						if (id == ""){
							logWarning("Invalid id: "+id);
						}else{
							currentWay->id = std::stoi(id);
						}		
					}else{
						logWarning("Invalid elment type for 'way'");
					}
				}else{
					logWarning("Not 'way' or 'node'");
				}
			}
		}
	}

	struct SNode : public CStreetMap::SNode{
		TNodeID id;
		TLocation loc;

		std::vector<std::tuple<std::string, std::string>> atr;
		std::map<std::string, std::string> atrMap;

		~SNode(){};
		// Returns the id of the SNode
		TNodeID ID() const noexcept{
			return id;
		};

		// Returns the lat/lon location of the SNode
		TLocation Location() const noexcept{
			return loc;
		};

		// Returns the number of attributes attached to the SNode
		std::size_t AttributeCount() const noexcept{
			return atr.size();
		};

		// Returns the key of the attribute at index, returns empty string if index
		// is greater than or equal to AttributeCount()
		std::string GetAttributeKey(std::size_t index) const noexcept{
			if (index >= AttributeCount()){
				return "";
			}
			return std::get<0>(atr.at(index));
		};

		// Returns if the attribute is attached to the SNode
		bool HasAttribute(const std::string &key) const noexcept{
			return atrMap.find(key) != atrMap.end();
		};

		// Returns the value of the attribute specified by key, returns empty string
        // if key hasn't been attached to SNode
		std::string GetAttribute(const std::string &key) const noexcept{
			// std::cout << "GET ATTRIBUTE" <<std::endl;
			if (atrMap.find(key) != atrMap.end()){
				// std::cout << "FOUND: "<<key << std::endl;
				return atrMap.at(key);
			}
			return "";
		};
	};

	struct SWay : public CStreetMap::SWay{
		TWayID id;
		std::vector<TNodeID> nodes;
		std::vector<std::tuple<std::string, std::string>> atr;
		std::map<std::string, std::string> atrMap;

		~SWay(){};

		// Returns the id of the SWay
		TWayID ID() const noexcept{
			return id;
		};

		// Returns the number of nodes in the way
		std::size_t NodeCount() const noexcept{
			return nodes.size();
		};

		// Returns the node id of the node at index, returns InvalidNodeID if index
        // is greater than or equal to NodeCount()
		TNodeID GetNodeID(std::size_t index) const noexcept{
			if (index >= NodeCount()){
				return InvalidNodeID;
			}
			return nodes.at(index);
		};

		// Returns the number of attributes attached to the SWay
		std::size_t AttributeCount() const noexcept{
			return atr.size();
		};

		// Returns the key of the attribute at index, returns empty string if index
        // is greater than or equal to AttributeCount()
		std::string GetAttributeKey(std::size_t index) const noexcept{
			if (index >= AttributeCount()){
				return "";
			}
			return std::get<0>(atr.at(index));
		};

		// Returns if the attribute is attached to the SWay
		bool HasAttribute(const std::string &key) const noexcept{
			return atrMap.find(key) != atrMap.end();
		};

		// Returns the value of the attribute specified by key, returns empty string
        // if key hasn't been attached to SWay
		std::string GetAttribute(const std::string &key) const noexcept{
			if (HasAttribute(key)){
				return atrMap.at(key);
			}
			return "";
		};
	};
};

// Constructor for the Open Street Map
COpenStreetMap::COpenStreetMap(std::shared_ptr<CXMLReader> src){
	DImplementation = std::make_unique<COpenStreetMap::SImplementation>(src);
}

// Destructor for the Open Street Map
COpenStreetMap::~COpenStreetMap() = default;

// Returns the number of nodes in the map
std::size_t COpenStreetMap::NodeCount() const noexcept{
	return DImplementation->Nodes.size();
};

// Returns the number of ways in the map
std::size_t COpenStreetMap::WayCount() const noexcept {
	return DImplementation->Ways.size();
};

// Returns the SNode associated with index, returns nullptr if index is
// larger than or equal to NodeCount()
std::shared_ptr<CStreetMap::SNode> COpenStreetMap::NodeByIndex(std::size_t index) const noexcept{
	if (index >= NodeCount()){
		return nullptr;
	}
	return DImplementation->Nodes.at(index);
};

// Returns the SNode with the id of id, returns nullptr if doesn't exist
std::shared_ptr<CStreetMap::SNode> COpenStreetMap::NodeByID(TNodeID id) const noexcept{
	if (DImplementation->NodesMap.find(id) != DImplementation->NodesMap.end()){
		return DImplementation->NodesMap.at(id);
	}
	return nullptr;
};

// Returns the SWay associated with index, returns nullptr if index is
// larger than or equal to WayCount()
std::shared_ptr<CStreetMap::SWay> COpenStreetMap::WayByIndex(std::size_t index) const noexcept{
	if (index >= WayCount()){
		return nullptr;
	}
	return DImplementation->Ways.at(index);
};

// Returns the SWay with the id of id, returns nullptr if doesn't exist
std::shared_ptr<CStreetMap::SWay> COpenStreetMap::WayByID(TWayID id) const noexcept{
	if (DImplementation->WaysMap.find(id) != DImplementation->WaysMap.end()){
		return DImplementation->WaysMap.at(id);
	}
	return nullptr;
};

