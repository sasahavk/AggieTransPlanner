#include "DSVWriter.h"
#include "DataSink.h"
#include <vector>
#include <iostream>

struct CDSVWriter::SImplementation{
	std::shared_ptr< CDataSink > sink;
	char delimiter;
	bool quoteall;
	bool HasRow;
	SImplementation(std::shared_ptr< CDataSink > snk, char del, bool qall){
		sink = snk;
		HasRow = false;
		if (del == '"'){
			del = ',';
		}
		delimiter = del;
		quoteall = qall;
	};

	bool WriteRow(const std::vector<std::string> &row){
		if (HasRow){
			sink->Put('\n');
		}else{
			HasRow = true;
		}
		
		bool shouldQuote;
		for (size_t i = 0; i < row.size(); i++){
			std::string current = row.at(i);
			if (quoteall || current.find(delimiter)!=std::string::npos || current.find('\n')!=std::string::npos  || current.find('"') !=std::string::npos){
				shouldQuote = true;
			}else{
				shouldQuote = false;
			}
			if (shouldQuote){
				std::string escaped;
				for (char c: current){
					if(c == '"'){
						escaped += "\"\"";
					}else{
						escaped += c;
					}
				}
				current = "\"" + escaped + "\"";
			}

			std::vector<char> letters(current.begin(), current.end()); 

			if (!sink->Write(letters)){
				return false;
			};

			if (i != row.size()-1){
				if (!sink->Put(delimiter)){
					return false;
				};
			}
		}

		return true;
	};
};

// Destructor for DSV writer
CDSVWriter::~CDSVWriter() = default;

// Constructor for DSV writer, sink specifies the data destination, delimiter
// specifies the delimiting character, and quoteall specifies if all values
// should be quoted or only those that contain the delimiter, a double quote,
// or a newline
CDSVWriter::CDSVWriter(std::shared_ptr<CDataSink> sink, char delimiter, bool quoteall){
	DImplementation = std::make_unique<CDSVWriter::SImplementation>(sink, delimiter, quoteall);
};

// Returns true if the row is successfully written, one string per column
// should be put in the row vector
bool CDSVWriter::WriteRow(const std::vector<std::string> &row){
	return DImplementation->WriteRow(row);
};