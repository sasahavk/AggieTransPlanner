### Class CXMLWriter
- **Files:** [XMLWriter.cpp](../src/XMLWriter.cpp)
- **Description:** 
    - `CXMLWriter`: A class for writing XML formatted strings from a CXMLEntity. CXMLWriter keeps track of all the start elements and whether they were closed by addition of an end element. Member functions `Flush()` writes all the pending end elements to the DataSink
- **Prameters:** 
    - `std::shared_ptr<CDataSink> sink`: A shared pointer to a `CDataSink` object where CXMLWriter writes the CSV/TSV content.
- **Class Definition:**
    ```cpp
    class CXMLWriter{
        private:
            struct SImplementation;
            std::unique_ptr<SImplementation> DImplementation;
            
        public:
            CXMLWriter(std::shared_ptr< CDataSink > sink);
            ~CXMLWriter();
            
            bool Flush();
            bool WriteEntity(const SXMLEntity &entity);
    };
    ```
- **Example:**
    ```cpp
    #include "XMLWriter.h"
    #include "XMLEntity.h"
    #include "StringDataSink.h"
    #include <iostream>
    #include <memory>

    int main(){
        // Create a mock CXMLEntity of type StartElement
        SXMLEntity startEntity;
        startEntity.DNameData="book";
        startEntity.DType = SXMLEntity::EType::StartElement;
        startEntity.SetAttribute("pages","500");

        // Create a mock CStringDataSink, where XML string will be written into
        std::shared_ptr<CStringDataSink> sink= std::make_shared<CStringDataSink>();

        // Create a XMLWriter
        std::unique<CXMLWriter> w = std::make_unique<CXMLWriter>(sink);

        // Write the entity to DataSink with the writer
        if (!w->WriteEntity(startEntity)){
            // ERROR HANDLING
            return 1;
        }
        std::cout << sink->String() << std::endl; // EXPECTED: '<book pages=\"500\">'

        // Flush to write pending end elements (i.e. end elements for start elements which were not closed)
        if (!w->Flush()){
            // ERROR HANDLING
            retunr 1;
        }
        std::cout << sink->String() << std::endl; // EXPECTED: '<book pages=\"500\"></book>'

        return 0;
    }
    ```