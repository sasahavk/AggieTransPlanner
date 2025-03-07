#include "XMLReader.h"
#include "XMLEntity.h"
#include "DataSource.h"
#include <expat.h>
#include <queue>
#include <iostream>

const int BUFSIZE= 4096;

struct CXMLReader::SImplementation{
	std::shared_ptr<CDataSource> Source; // Used in parsing
	XML_Parser Parser; // expat.XML_Parser
	std::queue<SXMLEntity> Entities; // FIFO, elements parsed are stored in queue
	bool ParsingComplete; // To manage state of parsing

	SImplementation(std::shared_ptr<CDataSource> src){
		Source = src;
		Parser = XML_ParserCreate(NULL);
		ParsingComplete = false;
		XML_SetUserData(Parser, this);
		XML_SetElementHandler(Parser, StartHandleXML, EndHandleXML);
		XML_SetCharacterDataHandler(Parser, CharacterXML);
	}

	static void StartHandleXML(void *data, const char *name, const char **attr){
		SImplementation *dataImp = static_cast<SImplementation*>(data);
		SXMLEntity entity;
		entity.DNameData = name;
		entity.DType = SXMLEntity::EType::StartElement;
	
		for (int i = 0; attr[i] != nullptr; i += 2) {
			entity.SetAttribute(attr[i], attr[i+1]);
		}
	
		dataImp->Entities.push(entity);
	}

	static void EndHandleXML(void *data, const char *name){
		SImplementation *dataImp = static_cast<SImplementation*>(data);
		SXMLEntity entity;
		entity.DNameData = name;
		entity.DType = SXMLEntity::EType::EndElement;
	
		dataImp->Entities.push(entity);
	}

	static void CharacterXML(void *data, const XML_Char *s, int len){
		SImplementation *dataImp = static_cast<SImplementation*>(data);
		std::string text(s, len);

		if (text.find_first_not_of(" \n\t\r") == std::string::npos) {
			return;
		}
	
		if (!dataImp->Entities.empty() && dataImp->Entities.back().DType == SXMLEntity::EType::CharData) {
			dataImp->Entities.back().DNameData += text; // Append to existing CharData
		} else {
			SXMLEntity entity;
			entity.DNameData = text;
			entity.DType = SXMLEntity::EType::CharData;
			dataImp->Entities.push(entity);
		}
	}

	bool Parse(){
		if (ParsingComplete){
			return false;
		}
		std::vector<char> buf(BUFSIZE);
		while (Source->Read(buf, BUFSIZE)){
			if(!XML_Parse(Parser, buf.data(), buf.size(), XML_FALSE )){
				return false;
			}
		}

		if (!XML_Parse(Parser, "", 0, XML_TRUE)){
			return false;
		}
		ParsingComplete = true;
		return true;
	}
};

// Destructor for XML reader
CXMLReader::~CXMLReader() = default;

// Constructor for XML reader, src specifies the data source
CXMLReader::CXMLReader(std::shared_ptr< CDataSource > src){
	DImplementation = std::make_unique<CXMLReader::SImplementation>(src);
}

// Returns true if all entities have been read from the XML
bool CXMLReader::End()const{
	return DImplementation->ParsingComplete && DImplementation->Entities.empty();
}

// Returns true if the entity is successfully read if skipcdata
// is true only element type entities will be returned
bool CXMLReader::ReadEntity(SXMLEntity &entity, bool skipcdata){
	// std::cout << "READ" << std::endl;
	if (!DImplementation->ParsingComplete){
		DImplementation->Parse(); // Will run once per all calls to ReadEntity 
	}
	if (!DImplementation->Entities.empty()){
		// std::cout << "READING ENTITY" << std::endl;
		if (skipcdata){
			entity = DImplementation->Entities.front(); // get next entity
			DImplementation->Entities.pop(); // remove the entity from the queue

			while (!DImplementation->Entities.empty() && entity.DType == SXMLEntity::EType::CharData){
				entity = DImplementation->Entities.front(); 
				DImplementation->Entities.pop(); 
			}
			return true;
		}
		entity = DImplementation->Entities.front(); 
		DImplementation->Entities.pop(); 
		return true;
	}
	// std::cout << "NOTHING READ" <<std::endl;
	return false;
}