### Class CDSVReader
- **Files:** [DSVReader.cpp](../src/DSVReader.cpp)
- **Description:** 
    - `CDSVReader` (Delimiter Separated Value Reader) is a class for reading delimiter-separated files, such as CSV (comma-separated values) or TSV (tab-separated values). It uses the PIMPL (Pointer to Implementation) idiom to encapsulate implementation details, enhancing modularity and reducing compilation dependencies.
- **Prameters:** 
    - `std::shared_ptr<CDataSource> src`: A shared pointer to a `CDataSource` object providing the input data (e.g., a file or string containing CSV/TSV content).
    - `char delimiter`: The character used to separate values within a row. Special case: if `delimiter` is a double quote (`"`), `CDSVReader` interprets it as a comma (`,`).
- **Class Definition:**
    ```cpp
    class CDSVReader{
        private:
            struct SImplementation;
            std::unique_ptr<SImplementation> DImplementation;

        public:
            CDSVReader(std::shared_ptr< CDataSource > src, char delimiter);
            ~CDSVReader();

            bool End() const;
            bool ReadRow(std::vector<std::string> &row);
    };
    ```
- **Example:**
    ```cpp
    #include <CDSVReader.h>
    #include <CStringDataSource.h>
    #include <memory>
    #include <vector>
    #include <string>
    #include <iostream>

    int main(){
        // Mock input with tab-separated values
        const std::string src = "one\ttwo\tthree\n"; 
        std::shared_ptr<CStringDataSource> t1DSrc = std::make_shared<CStringDataSource>(src); 

        // Construct a reader
        std::unique_ptr<CDSVReader> r = std::make_unique<CDSVReader>(t1DSrc, tab);
        std::vector<std::string> row; // destination where DSVReader will read into

        // Read first row
        if (!r->ReadRow(r)){ 
            // ERROR HANDLING
            return 1;
        }

        std::cout << row.at(0) << std::endl;  // EXPECTED: 'one'
        std::cout << row.at(1) << std::endl;  // EXPECTED: 'two'
        std::cout << row.at(2) << std::endl;  // EXPECTED: 'three'
        return 0;
    }
    ```


