#include <iostream>
#include <bits/stdc++.h>

void soln(std::istream& input){

    std::string line = "";
    int num_safe = 0;
    while( getline(input, line) ){
        std::stringstream s{line};
        int prev_inc = 2;
        bool safe = true;
        int prev;
        int curr;
        s >> prev;
        while( s >> curr ){
            int diff = curr - prev;
            int inc = diff > 0;
            diff = std::abs(diff);
            if((prev_inc < 2 && prev_inc != inc) || diff < 1 || diff > 3){
                    safe = false;
                    break;
                }
            prev_inc = inc;
            prev = curr;
        } // done w/ current line

        if(safe) ++num_safe;
    }
    std::cout << "Number of safe reports: " << num_safe << std::endl;
}

bool levelSafe(std::vector<int>& data){

    int size = data.size();
    int prev_inc = 2;
    for(int i = 1; i < size; ++i){
        int diff = data[i] - data[i-1];
        int inc = diff > 0;
        diff = abs(diff);
        if((prev_inc < 2 && prev_inc != inc) || diff < 1 || diff > 3)
            return false;
        prev_inc = inc;
    }
    return true;
}

void soln2(std::istream& input){

    std::string line = "";
    int num_safe = 0;
    while( getline(input, line) ){
        std::stringstream s{line};
        std::vector<int> data;
        int curr;
        while( s >> curr ){ data.push_back(curr); }

        if(levelSafe(data)){ ++num_safe; continue; }

        int size = data.size();
        bool safe = false;
        for(int i = 0; i < size; ++i){
            std::vector<int> temp{data};
            temp.erase(temp.begin() + i);
            if(levelSafe(temp)) { safe = true; break; }
        }

        if(safe) ++num_safe;
    }
    std::cout << "Number of safe reports: " << num_safe << std::endl;
}
int main() {
    soln2(std::cin);
    return 0;
}