# COMPILER AND COMPILER FLAGS
CXX = g++
CXXFLAGS = -Wall -std=c++17 -I include -I /usr/include/gtest -pthread

# DIRECTORIES
SRC_DIR = src
TEST_SRC_DIR = testsrc
INCLUDE_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# TEST SRC AND OBJ FILES
TEST_SRCS = $(wildcard $(TEST_SRC_DIR)/*.cpp) 
TEST_OBJECTS = $(patsubst $(TEST_SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(TEST_SRCS))

GTEST_LIBS = -lgtest_main -lgtest -pthread# Google Test libraries

# (cmd) CALLS create_dir WITH TEST_TARGET
all: create_dirs $(BIN_DIR)/teststrutils $(BIN_DIR)/teststrdatasource $(BIN_DIR)/teststrdatasink $(BIN_DIR)/testdsv $(BIN_DIR)/testxml $(BIN_DIR)/testcsvbs $(BIN_DIR)/testosm $(BIN_DIR)/testcsvbsi $(BIN_DIR)/testdpr

# (cmd) CREATE bin AND obj DIRECTORIES
create_dirs:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# COMPILE TEST FILES
$(OBJ_DIR)/%.o: $(TEST_SRC_DIR)/%.cpp# each .cpp file to .o file
	$(CXX) $(CXXFLAGS) -c $< -o $@


# COMPILE STRING FILES
$(OBJ_DIR)/StringUtils.o: $(SRC_DIR)/StringUtils.cpp $(INCLUDE_DIR)/StringUtils.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/StringUtils.cpp -o $@

$(OBJ_DIR)/StringDataSource.o: $(SRC_DIR)/StringDataSource.cpp $(INCLUDE_DIR)/StringDataSource.h $(INCLUDE_DIR)/DataSource.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/StringDataSource.cpp -o $@

$(OBJ_DIR)/StringDataSink.o: $(SRC_DIR)/StringDataSink.cpp $(INCLUDE_DIR)/StringDataSink.h $(INCLUDE_DIR)/DataSink.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/StringDataSink.cpp -o $@


# COMPILE DSV FILES
$(OBJ_DIR)/DSVReader.o: $(SRC_DIR)/DSVReader.cpp $(INCLUDE_DIR)/DSVReader.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/DSVReader.cpp -o $@

$(OBJ_DIR)/DSVWriter.o: $(SRC_DIR)/DSVWriter.cpp $(INCLUDE_DIR)/DSVWriter.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/DSVWriter.cpp -o $@


# COMPILE XML FILES
$(OBJ_DIR)/XMLReader.o: $(SRC_DIR)/XMLReader.cpp $(INCLUDE_DIR)/XMLReader.h $(INCLUDE_DIR)/XMLEntity.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/XMLReader.cpp -o $@ -lexpat

$(OBJ_DIR)/XMLWriter.o: $(SRC_DIR)/XMLWriter.cpp $(INCLUDE_DIR)/XMLWriter.h $(INCLUDE_DIR)/XMLEntity.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/XMLWriter.cpp -o $@ -lexpat


# COMPILE CSV BUS SYSTEM
$(OBJ_DIR)/CSVBusSystem.o: $(SRC_DIR)/CSVBusSystem.cpp $(INCLUDE_DIR)/BusSystem.h $(INCLUDE_DIR)/CSVBusSystem.h $(INCLUDE_DIR)/StreetMap.h $(INCLUDE_DIR)/DSVReader.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/CSVBusSystem.cpp -o $@ 

# COMPILE OPEN STREET MAP
$(OBJ_DIR)/OpenStreetMap.o: $(SRC_DIR)/OpenStreetMap.cpp $(INCLUDE_DIR)/OpenStreetMap.h $(INCLUDE_DIR)/StreetMap.h $(INCLUDE_DIR)/XMLReader.h $(INCLUDE_DIR)/XMLEntity.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/OpenStreetMap.cpp -o $@ -lexpat

# COMPILE BUS SYSTEM INDEXER
$(OBJ_DIR)/BusSystemIndexer.o: $(SRC_DIR)/BusSystemIndexer.cpp $(INCLUDE_DIR)/BusSystemIndexer.h $(INCLUDE_DIR)/BusSystem.h $(INCLUDE_DIR)/StreetMap.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/BusSystemIndexer.cpp -o $@ -lexpat

# COMPILE DIJKSTRA PATH READER
$(OBJ_DIR)/DijkstraPathRouter.o: $(SRC_DIR)/DijkstraPathRouter.cpp $(INCLUDE_DIR)/DijkstraPathRouter.h $(INCLUDE_DIR)/PathRouter.h
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/DijkstraPathRouter.cpp -o $@


# LINK EXECUTABLES
$(BIN_DIR)/teststrutils: $(OBJ_DIR)/StringUtils.o $(OBJ_DIR)/StringUtilsTest.o 
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS)

$(BIN_DIR)/teststrdatasource: $(OBJ_DIR)/StringDataSource.o $(OBJ_DIR)/StringDataSourceTest.o 
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS)

$(BIN_DIR)/teststrdatasink: $(OBJ_DIR)/StringDataSink.o $(OBJ_DIR)/StringDataSinkTest.o 
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS)

$(BIN_DIR)/testdsv: $(OBJ_DIR)/DSVReader.o $(OBJ_DIR)/DSVWriter.o $(OBJ_DIR)/DSVTest.o $(OBJ_DIR)/StringDataSource.o $(OBJ_DIR)/StringDataSink.o $(OBJ_DIR)/StringUtils.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS)

$(BIN_DIR)/testxml: $(OBJ_DIR)/XMLReader.o $(OBJ_DIR)/XMLWriter.o $(OBJ_DIR)/XMLTest.o $(OBJ_DIR)/StringDataSource.o $(OBJ_DIR)/StringDataSink.o 
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS) -lexpat

$(BIN_DIR)/testcsvbs: $(OBJ_DIR)/CSVBusSystem.o $(OBJ_DIR)/CSVBusSystemTest.o $(OBJ_DIR)/DSVReader.o $(OBJ_DIR)/StringDataSource.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS) 

$(BIN_DIR)/testosm: $(OBJ_DIR)/OpenStreetMap.o $(OBJ_DIR)/OSMTest.o $(OBJ_DIR)/XMLReader.o $(OBJ_DIR)/StringDataSource.o  $(OBJ_DIR)/StringUtils.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS) -lexpat

$(BIN_DIR)/testcsvbsi: $(OBJ_DIR)/BusSystemIndexer.o $(OBJ_DIR)/CSVBusSystemIndexerTest.o $(OBJ_DIR)/XMLReader.o $(OBJ_DIR)/StringDataSource.o $(OBJ_DIR)/CSVBusSystem.o $(OBJ_DIR)/DSVReader.o $(OBJ_DIR)/StringUtils.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS) -lexpat

$(BIN_DIR)/testdpr: $(OBJ_DIR)/DijkstraPathRouter.o $(OBJ_DIR)/DijkstraPathRouterTest.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_LIBS)

# cmd TEST (RUN)
test: $(BIN_DIR)/teststrutils $(BIN_DIR)/teststrdatasource $(BIN_DIR)/teststrdatasink $(BIN_DIR)/testdsv $(BIN_DIR)/testxml $(BIN_DIR)/testcsvbs $(BIN_DIR)/testosm $(BIN_DIR)/testcsvbsi $(BIN_DIR)/testdpr
	./$(BIN_DIR)/teststrutils
	./$(BIN_DIR)/teststrdatasource
	./$(BIN_DIR)/teststrdatasink
	./$(BIN_DIR)/testdsv
	./$(BIN_DIR)/testxml
	./$(BIN_DIR)/testcsvbs
	./$(BIN_DIR)/testosm
	./$(BIN_DIR)/testcsvbsi
	./$(BIN_DIR)/testdpr

# cmd CLEAN (recursively removes bin and obj directories)
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)