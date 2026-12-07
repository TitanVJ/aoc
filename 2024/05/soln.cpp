#include <iostream>
#include <bits/stdc++.h>

using List_t = std::vector<int>;
using Map_t = std::unordered_map<int, List_t>;

std::ostream& operator<<(std::ostream& os, const List_t& list){
    for(int i=0; i < list.size(); ++i){ os << list[i] << ((i==list.size()-1)? "":", "); }
    return os;
}

std::ostream& operator<<(std::ostream& os, const Map_t& map){
    for(const auto& [k, v] : map){ os << k << " | " << v << std::endl; }
    return os;
}

int centerPage(List_t& list){ return list[list.size()/2]; }

void setup(std::istream& input, Map_t& map, std::vector<List_t>& updates){
    std::string line;
    while( getline(input, line) ){
        if(line == "") break;
        int f = line.find('|');
        int a = std::stoi(line.substr(0, f));
        int b = std::stoi(line.substr(f+1));
        map[a].push_back(b);
    }

    while( getline(input, line) ) {
        List_t update;
        int f, start = 0;
        while(1){
            f = line.find(",", start);
            if(f == std::string::npos ){
                update.push_back(std::stoi(line.substr(start)));
                break;
            }
            update.push_back(std::stoi(line.substr(start, f)));
            start = f+1;
        }
        updates.push_back(update);
    }
}

void soln(std::istream& input){
    Map_t rules;
    std::vector<List_t> updates;
    setup(input, rules, updates);

    int sum = 0;
    for(auto& update : updates){
        std::unordered_map<int, bool> seen;

        bool correct = true;
        auto i = update.begin();
        for(; i != update.end(); ++i){ // go through pages in update
            List_t rule = rules[*i];
            seen[*i] = true;
            if(rule.size() == 0) continue;
            auto j = rule.begin();
            while( j != rule.end() ){ // check rules for the page
                if(seen.find(*j) != seen.end()) { correct = false; break; }
                ++j;
            }
            if(!correct) break;
        }
        if(correct){ sum += centerPage(update); }
    }
    std::cout << "Sum: " << sum << std::endl;
}

void soln2(std::istream& input){
    Map_t rules;
    std::vector<List_t> updates;
    setup(input, rules, updates);

    int sum = 0;
    for(int uidx = 0; uidx < updates.size(); ++uidx){
        List_t update = updates[uidx];
        std::unordered_map<int, int> seen;

        bool fixed = false;
        auto i = update.begin();
        for(int pidx = 0; pidx < update.size(); ++pidx){ // go through pages in update
            int page = update[pidx];
            List_t rule = rules[page];
            seen[page] = pidx;
            if(rule.size() == 0) continue;

            for(int rid = 0; rid < rule.size(); ++rid){ // itr the rules
                auto f = seen.find(rule[rid]);
                if(f != seen.end() && f->second < pidx){
                    int idx = f->second;
                    std::swap( update[pidx], update[f->second] );
                    std::swap( seen[page], seen[rule[rid]] );
                    pidx = idx; fixed = true;
                }
            }
        }
        if(fixed){ sum += centerPage(update); }
        fixed = false;
    }
    std::cout << "Sum: " << sum << std::endl;

}

int main() {
    soln2(std::cin);
    return 0;
}