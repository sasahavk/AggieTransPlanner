#include "PathRouter.h"
#include "DijkstraPathRouter.h"
#include "StreetMap.h"
#include <memory>
#include <map>
#include <queue>
#include <algorithm>
#include <iostream>
#include <any>

const double MAX_DOUBLE = std::numeric_limits<double>::max();
const double NO_PRED = -1;

struct CDijkstraPathRouter::SImplementation{
	struct Edge{
		CPathRouter::TVertexID src;
		CPathRouter::TVertexID dest;
		double weight;
	};
	struct Vertex{
		private:
			std::any Tag;
			CPathRouter::TVertexID Id;
			
		public:
			std::vector<Edge> Edges;
			Vertex(std::any tag, CPathRouter::TVertexID id): Tag(tag), Id(id){};
	
			void addEdge(CPathRouter::TVertexID dest, double weight){
				Edges.push_back(Edge{Id, dest, weight});
			}
			std::any getTag(){
				return Tag;
			}
			CPathRouter::TVertexID ID(){
				return Id;
			}
	};

	std::map<TVertexID, std::shared_ptr<Vertex>> Vertices;
	CPathRouter::TVertexID nextVertexID;
	SImplementation():nextVertexID(0){};

	CPathRouter::TVertexID AddVertex(std::any tag){
		auto v = std::make_shared<Vertex>(tag, nextVertexID);
		nextVertexID++;
		Vertices[v->ID()] = v;
		return v->ID();
	}
};


// Constructor for the Dijkstra Path Router
CDijkstraPathRouter::CDijkstraPathRouter(){
	DImplementation = std::make_unique<SImplementation>();
};

// Destructor for the Dijkstra Path Router
CDijkstraPathRouter::~CDijkstraPathRouter() = default;

// Returns the number of vertices in the path router
std::size_t CDijkstraPathRouter::VertexCount() const noexcept{
	return DImplementation->Vertices.size();
};

// Adds a vertex with the tag provided. The tag can be of any type.
CPathRouter::TVertexID CDijkstraPathRouter::AddVertex(std::any tag) noexcept{
	return DImplementation->AddVertex(tag);
};

// Gets the tag of the vertex specified by id if id is in the path router.
// A std::any() is returned if id is not a valid vertex ID.
std::any CDijkstraPathRouter::GetVertexTag(TVertexID id) const noexcept{
	if (DImplementation->Vertices.find(id) != DImplementation->Vertices.end()){
		return DImplementation->Vertices.at(id)->getTag();
	}
	return std::any();
};

// Adds an edge between src and dest vertices with a weight of weight. If
// bidir is set to true an additional edge between dest and src is added. If
// src or dest nodes do not exist, or if the weight is negative the AddEdge
// will return false, otherwise it returns true.
bool CDijkstraPathRouter::AddEdge(TVertexID src, TVertexID dest, double weight, bool bidir) noexcept{
	bool invalidSrc = DImplementation->Vertices.find(src) ==  DImplementation->Vertices.end();
	bool invalidDest = DImplementation->Vertices.find(dest) ==  DImplementation->Vertices.end();
	if (invalidSrc || invalidDest || weight < 0 ){
		return false;
	}

	auto srcV = DImplementation->Vertices.at(src);
	srcV->addEdge(dest, weight);
	if (bidir){
		auto destV = DImplementation->Vertices.at(dest);
		destV->addEdge(src, weight);
	}
	return true;
};

// Allows the path router to do any desired precomputation up to the deadline
bool CDijkstraPathRouter::Precompute(std::chrono::steady_clock::time_point deadline) noexcept{;
	return true;
};

// Returns the path distance of the path from src to dest, and fills out path
// with vertices. If no path exists NoPathExists is returned
double CDijkstraPathRouter::FindShortestPath(TVertexID src, TVertexID dest, std::vector<TVertexID> &path) noexcept{
	if (DImplementation->Vertices.find(src) == DImplementation->Vertices.end()){
		return CPathRouter::NoPathExists;
	}
	if (DImplementation->Vertices.find(dest) == DImplementation->Vertices.end()){
		return CPathRouter::NoPathExists;
	}

	auto cmp = [](const std::pair<TVertexID, double> &a, const std::pair<TVertexID, double> &b){
		return a.second > b.second;
	};

	std::priority_queue<std::pair<TVertexID, double>, std::vector<std::pair<TVertexID, double>>, decltype(cmp)> pq(cmp);
	pq.push({src, 0});
	std::vector<double> dist(VertexCount(), -1.0);
	std::vector<double> pred(VertexCount(), -1.0);

	dist[src] = 0.0;
	while(!pq.empty()){

		auto current = pq.top();
		pq.pop();
		// Dest found
		if (current.first == dest){
			break;
		}
		if (current.second > dist[dest] && dist[dest] != -1){
			continue;
		}

		// Add all edges which create new shortest paths
		for(auto e: DImplementation->Vertices.at(current.first)->Edges){
			if (dist[e.dest] == -1.0 ){
				dist[e.dest] = dist[current.first] + e.weight;
				pred[e.dest] = current.first;
				pq.push({e.dest, dist[e.dest]});

			}else if(dist[current.first] + e.weight < dist[e.dest]){
				dist[e.dest] = dist[current.first] + e.weight;
				pred[e.dest] = current.first;
				pq.push({e.dest, dist[e.dest]});
			}
		}
	}

	// Path not found
	if (dist[dest] == -1.0){
		path = {};
		return CPathRouter::NoPathExists;
	}

	// Get path by collecting predecessors until none left
	auto current = dest;
	path.push_back(current);
	while(pred[current] != src){
		path.push_back(pred[current]);
		current = pred[current];
	}
	path.push_back(src);
	reverse(path.begin(), path.end());

	return dist[dest];
};
// Test Failed: b'Fas[37 chars]ted: 0\nFastest Bus Path is as expected: 1\nFa[78 chars]d: 1' 
//           != b'Fas[37 chars]ted: 1\nFastest Bus Path is as expected: 1\nFa[78 chars]d: 1