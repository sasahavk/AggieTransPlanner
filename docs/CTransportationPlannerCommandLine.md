### Class CDijkstraTransportationPlanner
- **Files:** [DijkstraTransportationPlanner.cpp](../src/DijkstraTransportationPlanner.cpp)
- **Description:** 
    - `CDijkstraTransportationPlanner`: A concrete implementation of the `CTransportationPlanner` interface that uses Dijkstra’s algorithm to compute shortest and fastest paths between nodes in a transportation network, leveraging street maps and bus systems while supporting multiple transportation modes.
- **Class Definition:**
    ```cpp
    class CDijkstraTransportationPlanner : public CTransportationPlanner{
        private:
            struct SImplementation;
            std::unique_ptr<SImplementation> DImplementation;
        public:
            CDijkstraTransportationPlanner(std::shared_ptr<SConfiguration> config);
            ~CDijkstraTransportationPlanner();

            std::size_t NodeCount() const noexcept override;
            std::shared_ptr<CStreetMap::SNode> SortedNodeByIndex(std::size_t index) const noexcept override;

            double FindShortestPath(TNodeID src, TNodeID dest, std::vector< TNodeID > &path) override;
            double FindFastestPath(TNodeID src, TNodeID dest, std::vector< TTripStep > &path) override;
            bool GetPathDescription(const std::vector< TTripStep > &path, std::vector< std::string > &desc) const override;
    };
    ```
- **Example:**
    ```cpp
    // TODO:
    ```