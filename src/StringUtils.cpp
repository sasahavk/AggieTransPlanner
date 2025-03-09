#include "StringUtils.h"
#include <algorithm>
#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <functional>

namespace StringUtils{

std::string Slice(const std::string &str, ssize_t start, ssize_t end) noexcept{
    if (str.length() == 0){
        return "";
    }
    int cstart, cend;
    if (start < 0){
        cstart = str.length() + start;
    }else{
        cstart = start;
    }
    if (end <= 0){
        cend = str.length() + end;
    }else{
        cend = end;
        if (start < 0){
            cend +=1;
        }
    }

    if (cstart > cend){
        return "";
    }
    int n = cend - cstart;

    return str.substr(cstart, n);
}

std::string Capitalize(const std::string &str) noexcept{
    if (str.length()==0){
        return str;
    }
    std::string ret;
    for (size_t i = 0; i < str.length(); i++){
        if (isalpha(str[i])){
            if (i == 0){
                ret += toupper(str[i]); 
            }else{
                ret += tolower(str[i]);
            }
        }else{
            ret += str[i];
        }
    }
    return ret;
}

std::string Upper(const std::string &str) noexcept{
    if (str.length()==0){
        return str;
    }
    std::string ret = str;
    for (int i = 0; i <((int)ret.length()); i++){
        if (isalpha(ret[i])){
            ret[i] = std::toupper(ret[i]);
        }
    }
    return ret;
}

std::string Lower(const std::string &str) noexcept{
    if (((int)str.length())==0){
        return str;
    }
    std::string ret = str;
    for (int i = 0; i <((int)ret.length()); i++){
        if (isalpha(ret[i])){
            ret[i] = std::tolower(ret[i]);
        }
    }
    return ret;
}

std::string LStrip(const std::string &str) noexcept{
    if (((int)str.length())==0){
        return str;
    }
    int i=0;
    for (; i < ((int)str.length()); i++){
        if (!std::isspace(str.at(i))){
            break;
        }
    }
    return str.substr(i);
}

std::string RStrip(const std::string &str) noexcept{
    if (((int)str.length())==0){
        return str;
    }
    int i=((int)str.length())-1;
    for (; i >= 0; i--){
        if (!std::isspace(str.at(i))){
            break;
        }
    }
    return str.substr(0, i+1);
}

std::string Strip(const std::string &str) noexcept{
    std::string lstr = StringUtils::LStrip(str);
    return StringUtils::RStrip(lstr);
}

std::string Center(const std::string &str, int width, char fill) noexcept{
    if ((int)str.length() > width || !fill){
        return str;
    }
    int diff = width - (int)str.length();
    std::string ret = std::string(diff/2,fill) + str+std::string(diff - diff/2,fill);
    return ret;
}

std::string LJust(const std::string &str, int width, char fill) noexcept{
    if (((int)str.length()) > width || !fill){
        return str;
    }
    int diff = width - (int)str.length();
    return str+std::string(diff ,fill);
}

std::string RJust(const std::string &str, int width, char fill) noexcept{
    if (((int)str.length()) > width || !fill){
        return str;
    }
    int diff = width - (int)str.length();
    return std::string(diff ,fill) + str;
}

std::string Replace(const std::string &str, const std::string &old, const std::string &rep) noexcept{
    if (((int)str.length())==0 || ((int)old.length())==0){
        return "";
    }
    std::string ret = str;
    int found = (int) ret.find(old);
    while(found != -1){
        if (found == 0){
            ret = rep + ret.substr(found+old.length(), ret.length());
        }else if (found + old.length() == str.length()){
            ret = ret.substr(0,found) + rep;
        }else{
            ret = ret.substr(0,found) + rep + ret.substr(found+old.length(), ret.length());
        }
        found = (int) ret.find(old);
    }
    return ret;
}

std::vector< std::string > Split(const std::string &str, const std::string &splt) noexcept{
    if (str.length() == 0){
        return {};
    }

    std::vector<std::string> ret;
    // when splt=""
    if (splt.empty()) {
        std::istringstream stream(str);
        std::string word;
        while (stream >> word) { 
            ret.push_back(word);
        }
        return ret;
    }
    size_t start = 0;
    size_t end;

    // the loop searches of index where each next splt appears in str
    while((end = str.find(splt, start)) != std::string::npos){
        ret.push_back(str.substr(start, end - start));
        start = end +splt.length();
    }

    ret.push_back(str.substr(start)); // adds last part

    return ret;
}

std::string Join(const std::string &str, const std::vector< std::string > &vect) noexcept{
    std::string result;
    for (size_t i = 0; i < vect.size()-1; i++){
        result += vect[i]+str;
    }
    result += vect[vect.size()-1];
    return result;
}

std::string ExpandTabs(const std::string &str, int tabsize) noexcept{
    if (str.length()==0){
        return str;
    }
    std::string result;
    int add = tabsize;
    for (char ch : str) {
        if (tabsize == 0){
            if (ch == '\t'){
                continue;
            }else{
                result += ch;
            }
        }else{
            if (add == 0){
                add = tabsize;
            }
            if (ch == '\t') {
                result += std::string(add, ' ');  
                add = tabsize;
            } else {
                result += ch;
                add--;
            }
        }
    }
    return result;
}

// Approach used in this function is thought in ECS122A, dynamic programming
int EditDistance(const std::string &left, const std::string &right, bool ignorecase) noexcept{
    if (left.length() == 0){
        return right.length();
    }
    if (right.length() == 0){
        return left.length();
    }
    // create a 2d vector which will be used for dp approach
    std::vector<std::vector<int>> dp(right.length()+1, std::vector<int>(left.length()+1));

    // init columns, i.e. when right=""
    for(size_t i = 0; i < left.length(); i ++){
        dp[0][i+1] = i+1;
    }
    //init rows, i.e. when left=""
    for(size_t j = 0; j < right.length(); j++){
        dp[j+1][0] = j+1;
    }
    // compare function used when case sensitive
    std::function<bool(char, char)> compare = [](char x, char y){
        return x == y;
    };

    if (ignorecase){
        //compare when ignore case
        compare = [](char x, char y){
            return toupper(x) == toupper(y);
        };
    };
    // dynamically populate 2d array
    for (size_t j = 0; j < right.length(); j++){
        for (size_t i = 0; i < left.length(); i++){
            // if two elements at i and are the same 
            // the distance between two strings of i and j size is same as respective strings of i-1 and j-1 size
            if (compare(left[i], right[j])){
                dp[j+1][i+1] = dp[j][i]; 
            }else{
                if (dp[j][i+1] < dp[j+1][i]){
                    dp[j+1][i+1] = dp[j][i+1]+1;

                }else if(dp[j+1][i] < dp[j][i+1]){
                    dp[j+1][i+1] = dp[j+1][i]+1;
                }else{
                    dp[j+1][i+1] = dp[j+1][i];
                }
            }
        }
    }
    // FOR TESTING PURPOSES
    // for (size_t i = 0; i <= right.length(); i++){
    //     for (size_t j = 0; j <= left.length(); j++){
    //         std::cout << dp[i][j] << " ";
    //     }
    //     std::cout << std::endl;
    // }
    // bottom right element of the array is the distance between two strings
    return dp[right.length()][left.length()];
}
};