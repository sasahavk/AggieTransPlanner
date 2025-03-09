#include "DSVReader.h"
#include "DataSource.h"
# include <memory>
# include <iostream>

struct CDSVReader::SImplementation{
	std::shared_ptr< CDataSource > source;
	char delimiter;
	SImplementation(std::shared_ptr< CDataSource > src, char del){
		source = src;
		if (del == '"'){
			del = ',';
		}
		delimiter = del;
	};
	bool End(){
		return source->End();
	};

	bool ReadRow(std::vector<std::string> &row){
		if (End()) {
			return false;
		}


		std::string current;
		char c;
		bool inQuotes = false;
		bool fieldStarted = false;
		row.clear();

		// identify whether there are double quotes
		while (!source->End()) {
			source->Get(c);
			if (inQuotes) {
				if (c == '"') {
					bool isClosingQuote = true;
					if (!source->End()) {
						char next;
						if (source->Peek(next) && next == '"') {
							source->Get(next);
							current.push_back('"');
							isClosingQuote = false;
						} 
					}
					if (isClosingQuote){
						inQuotes = false;
					}
				}else{
					current.push_back(c);
				}
			} else {
				if (c == '"') {
					if (fieldStarted && !current.empty()) {
						if (!source->End()) {
							char next;
							if (source->Peek(next) && next == '"') {
								source->Get(next);
								current.push_back('"');
							} 
						}
                    } else {
                        inQuotes = true; 
                        fieldStarted = true;
                    }
				} else if (c == delimiter) {
					row.push_back(current);
					current.clear();
					fieldStarted = false;
				} else if (c == '\n') {
					if (!current.empty()) {
						row.push_back(current);
					}else if (row.empty()){
						row.push_back("");
					}
					return true;
				} else {
					current.push_back(c);
					fieldStarted = true;
				}
			}
		}
		if (!current.empty()){
			row.push_back(current);
		}

		return !row.empty();
	};
};

// Constructor for DSV reader, src specifies the data source and delimiter
// specifies the delimiting character
CDSVReader::CDSVReader(std::shared_ptr< CDataSource > src, char delimiter){
	DImplementation = std::make_unique<CDSVReader::SImplementation>(src, delimiter);
}

// Destructor for DSV reader
CDSVReader::~CDSVReader() = default;

// Returns true if all rows have been read from the DSV
bool CDSVReader::End() const{
	return DImplementation->End();
}

// Returns true if the row is successfully read, one string will be put in
// the row per column
bool CDSVReader::ReadRow(std::vector<std::string> &row){
	return DImplementation->ReadRow(row);
}