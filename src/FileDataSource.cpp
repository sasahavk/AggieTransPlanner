#include "FileDataSource.h"
#include <iostream>

CFileDataSource::CFileDataSource(const std::string &filename){
    // TODO: DELETE
    printf("%s\n", filename.c_str());

    DFile.open(filename);
    if(DFile.good()){
        DFile.peek();
    }
}

bool CFileDataSource::End() const noexcept{
    return DFile.eof();
}

bool CFileDataSource::Get(char &ch) noexcept{
    if(!DFile.good()){
        return false;
    }
    ch = DFile.get();
    if(ch != EOF){
        DFile.peek();
    }
    return ch != EOF;
}

bool CFileDataSource::Peek(char &ch) noexcept{
    if(!DFile.good()){
        return false;
    }
    ch = DFile.peek();
    return ch != EOF;
}

bool CFileDataSource::Read(std::vector<char> &buf, std::size_t count) noexcept{
    if(!DFile.good()){
        return false;
    }
    char TempCh;
    buf.clear();
    buf.reserve(count);
    while(buf.size() < count && Get(TempCh)){
        buf.push_back(TempCh);
    }
    return !buf.empty();
}
