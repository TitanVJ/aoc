#include <iostream>
#include <bits/stdc++.h>

void soln(std::istream& input){
    std::regex mul("mul\\((\\d{1,3}),(\\d{1,3})\\)");

    std::string str;
    int sum = 0;
    while( getline(input, str) ){
        auto str_begin = std::sregex_iterator(str.begin(), str.end(), mul);
        auto str_end = std::sregex_iterator();

        for(auto i = str_begin; i != str_end; ++i){
            std::smatch match = *i;
            int mul = std::stoi(match[1]) * std::stoi(match[2]);
            sum += mul;
        }
    }
    std::cout << "Sum: " << sum << std::endl;
}

void soln2(std::istream& input){
    std::regex r("mul\\((\\d{1,3}),(\\d{1,3})\\)|do\\(\\)|don't\\(\\)");

    std::string line;
    std::string text = "";
    int sum = 0;
    while( getline(input, line) ){ text += line; }

    auto rstart = std::sregex_iterator(text.begin(), text.end(), r);
    auto rend = std::sregex_iterator();

    bool doMul = true;
    for(auto i = rstart; i != rend; ++i){
        std::smatch match = *i;

        if(match.str() == "do()"){ doMul = true; }
        else if(match.str() == "don't()") { doMul = false; }
        else if(doMul){
            sum += std::stoi(match[1]) * std::stoi(match[2]);
        }
    }
    std::cout << "Sum: " << sum << std::endl;
}

int main() {
    soln2(std::cin);
    return 0;
}