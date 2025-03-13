#include <gtest/gtest.h>

#include "CSVBusSystem.h"
#include "DijkstraPathRouter.h"
#include "PathRouter.h"

TEST(DijkstraPathRouteter, SimpleTest){
	CDijkstraPathRouter cdpr = CDijkstraPathRouter();
	// Add Vertex
	cdpr.AddVertex("0");
	cdpr.AddVertex("1");
	cdpr.AddVertex("2");
	cdpr.AddVertex("3");
	cdpr.AddVertex("4");
	cdpr.AddVertex("5");

	// Add edges
	cdpr.AddEdge(0, 2, 9, true);
	cdpr.AddEdge(0, 5, 14, true);
	cdpr.AddEdge(0, 1, 7, true);
	cdpr.AddEdge(1,2,10,true);
	cdpr.AddEdge(1,3,15,true);
	cdpr.AddEdge(2,3,11,true);
	cdpr.AddEdge(2,5,2,true);
	cdpr.AddEdge(3,4,6,true);
	cdpr.AddEdge(5,4,9,true);
	
	//PATH 1
	std::vector<CPathRouter::TVertexID> path;
	std::vector<CPathRouter::TVertexID> expectedPath = {0,2,5,4};
	double expectedDistance = 20;
	EXPECT_EQ(cdpr.FindShortestPath(0,4,path), expectedDistance);
	EXPECT_EQ(path, expectedPath);

	// PATH 2
	std::vector<CPathRouter::TVertexID> pathTwo;
	std::vector<CPathRouter::TVertexID> expectedPathTwo = {3,2,5};
	double expectedDistanceTwo = 13;
	EXPECT_EQ(cdpr.FindShortestPath(3,5,pathTwo), expectedDistanceTwo);
	EXPECT_EQ(pathTwo, expectedPathTwo);
}

