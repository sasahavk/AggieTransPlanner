#include "XMLWriter.h"
#include "XMLEntity.h"
#include <iostream>
#include <stack>

struct CXMLWriter::SImplementation{
	std::shared_ptr<CDataSink> Sink;
	std::vector<char> Buffer;
	std::stack<std::string> PendingEndElements;
	// bool LastWasStartElement;
	SImplementation(std::shared_ptr<CDataSink> sink){
		Sink = sink;
	}
	bool WriteEntity(const SXMLEntity &entity){
		// For handling subsequent CharData
		if (!Buffer.empty() && entity.DType != SXMLEntity::EType::CharData){
			bool success = Sink->Write(Buffer);
			Buffer.clear();
			if (!success){
				return false;
			}
		}

		if (entity.DType == SXMLEntity::EType::StartElement){ // e.g. <div id="123">
			Buffer.push_back('<');
			Buffer.insert(Buffer.end(), entity.DNameData.begin(), entity.DNameData.end());

			// Write each of the ATTRIBUTES to the buffer
			for (size_t i = 0; i < entity.DAttributes.size(); i++){
				Buffer.push_back(' ');
				auto atr = entity.DAttributes.at(i);
				Buffer.insert(Buffer.end(), atr.first.begin(), atr.first.end());
				Buffer.push_back('=');
				Buffer.push_back('"');
				EscapeAndInsert(atr.second);
				Buffer.push_back('"');
			}
			Buffer.push_back('>');
			PendingEndElements.push(entity.DNameData);

		}else if (entity.DType == SXMLEntity::EType::EndElement){ // e.g. </div>
			if (!PendingEndElements.empty()){
				PendingEndElements.pop();
			}
			Buffer.push_back('<');
			Buffer.push_back('/');
			Buffer.insert(Buffer.end(), entity.DNameData.begin(), entity.DNameData.end());
			Buffer.push_back('>');

		}else if (entity.DType == SXMLEntity::EType::CompleteElement){ // e.g. <br />
			Buffer.push_back('<');
			Buffer.insert(Buffer.end(), entity.DNameData.begin(), entity.DNameData.end());
			for (auto atr : entity.DAttributes){
				Buffer.push_back(' ');
				Buffer.insert(Buffer.end(), atr.first.begin(), atr.first.end());
				Buffer.push_back('=');
				Buffer.push_back('"');
				EscapeAndInsert(atr.second);
				Buffer.push_back('"');
			}
			Buffer.push_back('/');
			Buffer.push_back('>');

		}else if (entity.DType == SXMLEntity::EType::CharData){
			EscapeAndInsert(entity.DNameData);
			return true;
		}else{
			return false;
		}
		
		if (!Buffer.empty()){
			bool success = Sink->Write(Buffer);
			Buffer.clear();
			return success;
		}
		return false;
	}

	void EscapeAndInsert(const std::string &data) {
		for (char c : data) {
			switch (c) {
				case '&': 
					Buffer.insert(Buffer.end(), {'&', 'a', 'm', 'p', ';'}); 
					break;
				case '"': 
					Buffer.insert(Buffer.end(), {'&', 'q', 'u', 'o', 't', ';'}); 
					break;
				case '\'': 
					Buffer.insert(Buffer.end(), {'&', 'a', 'p', 'o', 's', ';'}); 
					break;
				case '<': 
					Buffer.insert(Buffer.end(), {'&', 'l', 't', ';'}); 
					break;
				case '>': 
					Buffer.insert(Buffer.end(), {'&', 'g', 't', ';'}); 
					break;
				default: 
					Buffer.push_back(c);
			}
		}
	}
	bool Flush(){
		// Add all the pending end elements
		while (!PendingEndElements.empty()){
			std::string name = PendingEndElements.top();
			PendingEndElements.pop();
			Buffer.push_back('<');
			Buffer.push_back('/');
			Buffer.insert(Buffer.end(), name.begin(), name.end());
			Buffer.push_back('>');
		}
		//Write to the sink
		if (!Buffer.empty()){
			bool success = Sink->Write(Buffer);
			Buffer.clear();
			return success;
		}
		return false;
	}
};

// Constructor for XML writer, sink specifies the data destination
CXMLWriter::CXMLWriter(std::shared_ptr< CDataSink > sink){
	DImplementation = std::make_unique<CXMLWriter::SImplementation>(sink);
}

// Destructor for XML writer
CXMLWriter::~CXMLWriter() = default;

// Outputs all end elements for those that have been started
bool CXMLWriter::Flush(){
	return DImplementation->Flush();
}

// Writes out the entity to the output stream
bool CXMLWriter::WriteEntity(const SXMLEntity &entity){
	return DImplementation->WriteEntity(entity);
}