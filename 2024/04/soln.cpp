#include <iostream>
#include <bits/stdc++.h>

using Row_t = std::vector<char>;
using Grid_t = std::vector<Row_t>;
using Coor_t = std::pair<int, int>;
using Coors_t = std::array<Coor_t, 8>;

std::ostream& operator<<(std::ostream& os, const Row_t& row){
    for(auto n : row) os << n;
    return os;
}

std::ostream& operator<<(std::ostream& os, const Grid_t& grid){
    os << "Grid(" << grid.size() << "x" << grid[0].size() << "):\n";
    for(auto r : grid){ os << r << std::endl; }
    return os;
}

Coors_t eight(int r, int c){
    int up = r-3; int down = r+3;
    int left = c-3; int right = c+3;
    return { std::make_pair(up, left), std::make_pair(up, c), std::make_pair(up, right),
             std::make_pair(r, left), std::make_pair(r, right),
             std::make_pair(down, left), std::make_pair(down, c), std::make_pair(down, right)
            };
}

bool inGrid(Grid_t& g, Coor_t c){
    return c.first >= 0 && c.first < g.size()
            && c.second >= 0 && c.second < g[0].size();
}

bool xmas(Grid_t& g, Coor_t x, Coor_t s){

    int rAdj, cAdj;
    if(x.first == s.first) rAdj = 0;
    else rAdj = (x.first > s.first)? -1:1;
    if(x.second == s.second) cAdj = 0;
    else cAdj =  (x.second > s.second)? -1:1;

    int rows = g.size(); int cols = g[0].size();
    std::string str = {g[x.first][x.second], g[x.first + rAdj][x.second + cAdj],
                       g[x.first + 2*rAdj][x.second + 2*cAdj], g[s.first][s.second]};
    return str == "XMAS";
}

bool mas(Grid_t& g, Coor_t a){
    std::string mas = "MAS";
    std::string pos = { g[a.first-1][a.second+1],
                        g[a.first][a.second],
                        g[a.first+1][a.second-1]};

    std::string neg = { g[a.first-1][a.second-1],
                        g[a.first][a.second],
                        g[a.first+1][a.second+1]};
    // std::cout << a.first << "." << a.second << "\n";
    return (pos == mas || std::string{pos.rbegin(), pos.rend()} == mas)
            &&  (neg == mas || std::string{neg.rbegin(), neg.rend()} == mas);
}

int lookAround(Grid_t& grid, Coor_t x_coor){
    Coors_t coors = eight(x_coor.first, x_coor.second);
    std::string target = "XMAS";

    int count = 0;
    for(int i = 0; i < 8; ++i){
        Coor_t s_coor = coors[i];
        if(inGrid(grid, s_coor) && grid[s_coor.first][s_coor.second] == 'S'){
            count += xmas(grid, x_coor, s_coor);
        } // else move on
    }
    return count;
}

void soln(std::istream& input){
    std::string line;
    Grid_t grid;

    while(getline(input, line)){ grid.push_back({line.begin(), line.end()}); }

    int rows = grid.size(); int cols = grid[0].size();
    int count = 0;
    for(int r = 0; r < rows; ++r){
        for(int c = 0; c < cols; ++c){
            if(grid[r][c] == 'X'){
                count += lookAround(grid, {r,c});
            }
        }
    }
    std::cout << "Num XMAS: " << count << std::endl;

}

void soln2(std::istream& input){
    std::string line;
    Grid_t grid;

    while(getline(input, line)){ grid.push_back({line.begin(), line.end()}); }

    int rows = grid.size(); int cols = grid[0].size();
    int count = 0;
    for(int r = 0; r < rows; ++r){
        for(int c = 0; c < cols; ++c){
            if(grid[r][c] == 'A'){
                if( inGrid(grid, {r-1, c-1}) &&
                    inGrid(grid, {r+1, c+1}) &&
                    inGrid(grid, {r-1, c+1}) &&
                    inGrid(grid, {r+1, c-1})) {
                        bool b = mas(grid, {r,c}); count += b;
                    }
            }
        }
    }
    std::cout << "Num XMAS: " << count << std::endl;

}

int main() {
    soln2(std::cin);
    return 0;
}