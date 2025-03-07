### Class CDSVWriter
- **Files:** [DSVWriter.cpp](../src/DSVWriter.cpp)
- **Description:** 
    - `CDSVWriter` (Delimiter Separated Value Writer) is a class for writing delimiter-separated files, such as CSV (comma-separated values) or TSV (tab-separated values). It uses the PIMPL (Pointer to Implementation) idiom to encapsulate implementation details.
- **Prameters:** 
    - `std::shared_ptr<CDataSink> sink`: A shared pointer to a `CDataSink` object where DSVWriter writes the CSV/TSV content.
    - `char delimiter`: The character used to separate values within a row. Special case: if `delimiter` is a double quote (`"`), `CDSVWriter` interprets it as a comma (`,`).
    - `bool quoteall`: Boolean value specifying if all values should be quoted or only those containing delimiter, a double quote, or a newlinde
- **Class Definition:**
    ```cpp
    class CDSVWriter{
        private:
            struct SImplementation;
            std::unique_ptr<SImplementation> DImplementation;

        public:
            CDSVWriter(std::shared_ptr< CDataSink > sink, char delimiter, bool quoteall = false);
            ~CDSVWriter();

            bool WriteRow(const std::vector<std::string> &row);
    };
    ```
- **Example:**
    ```cpp
    #include <CDSVWriter.h>
    #include <CStringDataSink.h>
    #include <memory>
    #include <vector>
    #include <string>
    #include <iostream>

    int main(){
        // Create mock delimiter, row and sink object
        char delimiter = ',';
        const std::vector<std::string> row = {"one", "two", "three"};
        std::shared_ptr<CStringDataSink> sink= std::make_shared<CStringDataSink>();

        // Construct a Writer
        std::unique_ptr<CDSVWriter> w = std::make_unique<CDSVWriter>(sink, delimiter);

        // Write a row to the sink using DSVWriter
        if (!w->WriteRow(row)){
            // ERROR HANDLING
            return 1;
        }
        
        std::cout << sink->String() std::endl; // EXPECTED: 'one,two,three'

        return 0;
    }
    ```