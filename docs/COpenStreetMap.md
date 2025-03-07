### Class CCSVOpenStreetMap
- **Files:** [OpenStreetMap.cpp](../src/OpenStreetMap.cpp)
- **Description:** 
    - `COpenStreetMap`: An implementation of the abstract base class `CStreetMap`. It uses the PIMPL (Pointer to Implementation) idiom to encapsulate implementation details, enhancing modularity and reducing compilation dependencies.
- **Prameters:** 
    - `std::shared_ptr< CDSVReader > src`: A shared pointer to a `CDSVReader` object containing a OSMXML file with a collections of nodes, each with id, location and attributes, and ways, each with id, nodes ,and attributes. 
- **Class Definition:**
    ```cpp
    #include "XMLReader.h"
    #include "StreetMap.h"

    class COpenStreetMap : public CStreetMap{
        private:
            struct SImplementation;
            std::unique_ptr<SImplementation> DImplementation;

        public:
            COpenStreetMap(std::shared_ptr<CXMLReader> src);
            ~COpenStreetMap();

            std::size_t NodeCount() const noexcept override;
            std::size_t WayCount() const noexcept override;
            std::shared_ptr<CStreetMap::SNode> NodeByIndex(std::size_t index) const noexcept override;
            std::shared_ptr<CStreetMap::SNode> NodeByID(TNodeID id) const noexcept override;
            std::shared_ptr<CStreetMap::SWay> WayByIndex(std::size_t index) const noexcept override;
            std::shared_ptr<CStreetMap::SWay> WayByID(TWayID id) const noexcept override;
    };
    ```
- **Example:**
    ```cpp
    #include <iostream>
    #include "StringDataSource.h"
    #include "DSVReader.h"
    #include "CSVBusSystem.h"

    int main(){
        // Create mock data for stops (CSV) and routes (CSV)
        const std::string xmlStr = "<osm><node id=\"1\" lat=\"11\" lon=\"111\"><tag k=\"key1\" v=\"val1\"/></node><way id=\"2\"><nd ref=\"22\"/></way></osm>";

        // Create mock Data Source and Reader
        std::shared_ptr<CStringDataSource> xmlSrc = std::make_shared<CStringDataSource>(xmlStr);
        std::shared_ptr<CXMLReader> xmlRdr = std::make_unique<CXMLReader>(xmlSrc);

        // Create COpenStreetMap
        COpenStreetMap osm(xmlRdr);

        std::cout << osm.NodeCount() << std::endl; // EXPECTED: `1` (node: 1)

        // Find node by ID
        auto node = osm.NodeByID(1);
        std::cout << node->AttributeCount() << std::endl; // EXPECTED: '1'
        std::cout << node->GetAttribute(std::get<0>(t2Expected.at(0))) << std::endl; // EXPECTED: 'val1'
        std::cout << node->GetAttributeKey(0) << std::endl; // EXPECTED: 'key1
        
        std::cout << osm.WayCount() << std::ednl; // EXPECTED: `1` (node: 1)

        // Find way by ID
        auto way = osm.WayByID(2)
        std::cout << way.NodeCount() << std::endl; // EXPECTED: 1
        std::cout << way.GetNodeID(0) << std::endl; // EXPECTED: '2'

        return 0;
    }
    ```