#include <iostream>
#include <bits/stdc++.h>

void soln(std::istream& input){
    std::vector<int> left, right;
    int l, r;
    while(input >> l >> r){
        // std::cout << "left: " << l << " right: " << r << std::endl;
        left.push_back(l);
        right.push_back(r);
    }
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());

    int size = left.size();
    int sum = 0;
    for(int i = 0; i < size; ++i){
        // std::cout << "left: " << left[i] << " right: " << right[i] << std::endl;
        sum += std::abs(left[i] - right[i]);
    }
    std::cout << "Total: " << sum << std::endl;
}

void soln2(std::istream& input){
    std::vector<int> left;
    std::map<int, int> map;
    int L, R, size = 0;
    while(input >> L >> R){
        // std::cout << "left: " << l << " right: " << r << std::endl;
        left.push_back(L);
        map[R]++;
    }

    size = left.size();
    int sum = 0;
    for(int i = 0; i < size; i++){
        sum += left[i] * map[left[i]];
    }
    std::cout << "Total: " << sum << std::endl;

}

int main() {
    soln2(std::cin);
    return 0;
}