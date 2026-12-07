#include <iostream>
#include <bits/stdc++.h>

bool calc(std::vector<intmax_t>& nums, intmax_t target, intmax_t sum, int i){
    if( i >= nums.size() ) return target == sum;

    intmax_t mul = sum * nums[i];
    intmax_t add = sum + nums[i];
    ++i;
    return calc(nums, target, mul, i) || calc(nums, target, add, i);
}

bool calc2(std::vector<intmax_t>& nums, intmax_t target, intmax_t sum, int i){
    if( i >= nums.size() ) return target == sum;

    intmax_t mul = sum * nums[i];
    intmax_t add = sum + nums[i];
    intmax_t con = std::stoll(std::to_string(sum) + std::to_string(nums[i]));
    ++i;
    return calc2(nums, target, mul, i) ||
            calc2(nums, target, add, i) ||
            calc2(nums, target, con, i);
}

void soln(std::istream& input){
    std::string line;

    intmax_t sum = 0;

    while( getline(input, line)){
        std::stringstream s{line};
        std::string str; s >> str;
        intmax_t target = std::stoll(str.substr(0, str.length() -1));
        std::vector<intmax_t> nums;
        while( s >> str ) nums.push_back(std::stoll(str));
        if(calc(nums, target, 0, 0)) sum += target;
    }
    std::cout << "sum: " << sum << "\n";
}

void soln2(std::istream& input){
    std::string line;

    intmax_t sum = 0;
    while( getline(input, line)){
        std::stringstream s{line};
        std::string str; s >> str;
        intmax_t target = std::stoll(str.substr(0, str.length() -1));
        std::vector<intmax_t> nums;
        while( s >> str ) nums.push_back(std::stoll(str));
        if(calc2(nums, target, 0, 0)) sum += target;
    }
    std::cout << "sum: " << sum << "\n";

}

int main() {
    soln2(std::cin);
    return 0;
}