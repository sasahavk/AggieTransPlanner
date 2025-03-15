### Class CTransportationPlannerCommandLine
- **Files:** [TransportationPlannerCommandLine.cpp](../src/TransportationPlannerCommandLine.cpp)
- **Description:** 
    - `CTransportationPlannerCommandLine`: A class designed to provide a command-line interface for interacting with a CTransportationPlanner instance, processing user commands from a data source and outputting results or errors to specified sinks while leveraging a transportation planner for pathfinding operations.
- **Class Definition:**
    ```cpp
    class CTransportationPlannerCommandLine{
        private:
            struct SImplementation;
            std::unique_ptr<SImplementation> DImplementation;
        public:
            CTransportationPlannerCommandLine(std::shared_ptr<CDataSource> cmdsrc, std::shared_ptr<CDataSink> outsink, std::shared_ptr<CDataSink> errsink, std::shared_ptr<CDataFactory> results, std::shared_ptr<CTransportationPlanner> planner);
            ~CTransportationPlannerCommandLine();
            bool ProcessCommands();
    };
    ```
- **Example:**
    ```cpp
    // TODO
    ```