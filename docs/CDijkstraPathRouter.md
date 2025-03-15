### Class CDijkstraPathRouter
- **Files:** [DijkstraPathRouter.cpp](../src/DijkstraPatRouters.cpp)
- **Description:** 
    - `CDijkstraPathRouter`: A concrete implementation of the `CPathRouter` interface that uses Dijkstra’s algorithm to find the shortest path between vertices in a weighted graph. It manages vertices and edges internally while providing efficient pathfinding capabilities.
- **Class Definition:**
    ```cpp
    #include "PathRouter.h"
    #include <memory>

    class CDijkstraPathRouter : public CPathRouter{
        private:
            struct SImplementation;
            std::unique_ptr<SImplementation> DImplementation;
        public:
            CDijkstraPathRouter();
            ~CDijkstraPathRouter();

            std::size_t VertexCount() const noexcept;
            TVertexID AddVertex(std::any tag) noexcept;
            std::any GetVertexTag(TVertexID id) const noexcept;
            bool AddEdge(TVertexID src, TVertexID dest, double weight, bool bidir = false) noexcept;
            bool Precompute(std::chrono::steady_clock::time_point deadline) noexcept;
            double FindShortestPath(TVertexID src, TVertexID dest, std::vector<TVertexID> &path) noexcept;
    };
    ```
- **Example:**
    ```cpp
    #include "DijkstraPathRouter.h"
    #include <iostream>
    #include <string>

    int main() {
        //Create an instance of CDijkstraPathRouter
        CDijkstraPathRouter router;

        //Add vertices with string tags
        CPathRouter::TVertexID v0 = router.AddVertex(std::string("A"));
        CPathRouter::TVertexID v1 = router.AddVertex(std::string("B"));
        CPathRouter::TVertexID v2 = router.AddVertex(std::string("C"));

        // Add edges with weights
        router.AddEdge(v0, v1, 4.0); // A->B, weight 4
        router.AddEdge(v1, v2, 3.0); // B->C, weight 3
        router.AddEdge(v0, v2, 8.0);// A->C, weight 8

        auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(1);
        router.Precompute(deadline);

        // Find shortest path from A (v0) to C (v2)
        std::vector<CPathRouter::TVertexID> path;
        double distance = router.FindShortestPath(v0, v2, path);

        // Output results
        if (distance != CPathRouter::NoPathExists) {
            std::cout << "Shortest distance from A to C: " << distance << " units\n";
            std::cout << "Path: ";
            for (auto vertex : path) {
                auto tag = std::any_cast<std::string>(router.GetVertexTag(vertex));
                std::cout << tag << " ";
            }
            std::cout << "\n";
        } else {
            std::cout << "No path exists from A to C.\n";
        }

        return 0;
    }
```