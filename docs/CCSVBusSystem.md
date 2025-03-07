### Class CCSVBusSystem
- **Files:** [CSVBusSystem.cpp](../src/CSVBusSystem.cpp)
- **Description:** 
    - `CCSVBusSystem`: An implementation of the abstract base class `CBusSystem`. It uses the PIMPL (Pointer to Implementation) idiom to encapsulate implementation details, enhancing modularity and reducing compilation dependencies.
- **Prameters:** 
    - `std::shared_ptr< CDSVReader > stopsrc`: A shared pointer to a `CDSVReader` object containing a CSV file containing a collection of stops, each with a respective `stopID` and a `nodeID`
    - `std::shared_ptr< CDSVReader > routesrc`: A shared pointer to a `CDSVReader` object containing a CSV file containing a collection of routes, each with a respective `std::string name` and a collection of stops `TStopID`
- **Class Definition:**
    ```cpp
    #include "BusSystem.h"
    #include "DSVReader.h"

    class CCSVBusSystem : public CBusSystem{
        private:
            struct SImplementation;
            std::unique_ptr< SImplementation > DImplementation;
        public:
            CCSVBusSystem(std::shared_ptr< CDSVReader > stopsrc, std::shared_ptr< CDSVReader > routesrc);
            ~CCSVBusSystem();

            std::size_t StopCount() const noexcept override;
            std::size_t RouteCount() const noexcept override;
            std::shared_ptr<SStop> StopByIndex(std::size_t index) const noexcept override;
            std::shared_ptr<SStop> StopByID(TStopID id) const noexcept override;
            std::shared_ptr<SRoute> RouteByIndex(std::size_t index) const noexcept override;
            std::shared_ptr<SRoute> RouteByName(const std::string &name) const noexcept override;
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
    const std::string stops = "stop,node\n1,11\n2,22";
	const std::string routes = "route,stop\nA,11\nA,22";

    // Create mock Data Source and Reader for stops
    std::shared_ptr<CStringDataSource> stopSrc = std::make_shared<CStringDataSource>(stop);
	std::shared_ptr<CDSVReader> stopRdr = std::make_unique<CDSVReader>(stopSrc, ',');

    // Create mock Data Srouce and reader for routes
	std::shared_ptr<CStringDataSource> routeSrc = std::make_shared<CStringDataSource>(routeStr);
	std::shared_ptr<CDSVReader> routeRdr = std::make_unique<CDSVReader>(routeSrc, ',');

    // Create CSVBusSytem
	CCSVBusSystem bs = CCSVBusSystem(stopRdr, routeRdr);

    std::cout << bs.StopCount() << std::ednl; // EXPECTED: `2` (stops: 1,2)

    // Find stop by ID
    auto firstStop = bs.StopByID(1);
	std::cout << firstStop->NodeID() << std::endl; // EXPECTED: `11` (stop 1)

    // Find stop by Index
    auto secondStop = bs.StopByIndex(1);
	std::cout << firstStop->NodeID() << std::endl; // EXPECTED: `22` (stop 2)

    std::cout << bs.RouteCount() << std::ednl; // EXPECTED: `2` (routes: A,B)

    // Find route by Name
	auto firstRoute = bs.RouteByName("A"); 
    std::cout << first->StopCount() << std::endl; // EXPECTED: '2'
    std::cout << first->GetStopID(0) << std::endl; // EXPECTED: '11'
    std::cout << first->GetStopID(1) << std::endl; // EXPECTED: '12'

    // Find route by index
	auto secondRoute = bs.RouteByIndex(1);
    std::cout << secondRoute->StopCount() << std::endl; // EXPECTED: '2'
    std::cout << secondRoute->GetStopID(0) << std::endl; // EXPECTED: '21'
    std::cout << secondRoute->GetStopID(1) << std::endl; // EXPECTED: '22'

    return 0;
}
```