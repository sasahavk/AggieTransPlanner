### Class CXMLReader
- **Files:** [XMLReader.cpp](../src/XMLReader.cpp)
- **Description:** 
    - `XMLReader`: XMLReader is a class for reading XML files. It uses the PIMPL (Pointer to Implementation) idiom to encapsulate implementation details, enhancing modularity and reducing compilation dependencies.
- **Prameters:** 
    - `std::shared_ptr<CDataSource> src`: A shared pointer to a `CDataSource` object providing an XML file or XML-style formatted stirng.
    - `bool skipcdata`: A boolean value for controlling whethe XMLEntities of type CharData shoul be skipped
- **Class Definition:**
    ```cpp
    class CXMLReader{
    private:
        struct SImplementation;
        std::unique_ptr<SImplementation> DImplementation;
        
    public:
        CXMLReader(std::shared_ptr< CDataSource > src);
        ~CXMLReader();
        
        bool End() const;
        bool ReadEntity(SXMLEntity &entity, bool skipcdata = false);
    };
    ```
- **Example:**
    ```cpp
    #include "XMLReader.h"
    #include "XMLEntity.h"
    #include "StringDataSource.h"

    #include <memory>
    #include <string>
    #include <iostream>

    int main(){
        // Mock XML string and DataSource
        char delimiter = ',';
        std::string xmlString = R"(<root attr="value"><child>Text</child></root>)";
        std::shared_ptr<CDataSource> src = std::make_shared<CStringDataSource>(xmlString);

        // Construct a CXMLReader
        std::unique<CXMLReader> r = std::make_unique<CXMLReader>(src);

        // Create a target CXMLEntity where Reader will read into
        SXMLEntity entity;
        if (!r->ReadEnity(entity)){
            // ERROR HANDLING 
            return 1;
        }

        std::cout << entity.DNameData >> std::endl; // EXPECTED: 'root'
        std::cout << entity.AttributeExists("attr") << std::endl; // EXPECTED: 'val'
        
        return 0;
    }
    ```