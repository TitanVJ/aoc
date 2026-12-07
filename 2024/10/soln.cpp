#include <iostream>
#include <bits/stdc++.h>

const std::string Colour[4] = {
        "\033[0;34m",   // Blue
        "\033[0;37m",   // White
        "\033[0m"       // reset
};

struct cell {
    int value;
    bool visited;
    cell(int a, bool b): value{a}, visited{b} {}
};
using Cell_t = struct cell;
using Row_t = std::vector<Cell_t>;
using Grid_t = std::vector<Row_t>;
using Coor_t = std::pair<int, int>;
using Coor_l = std::vector<Coor_t>;

std::ostream& operator<<(std::ostream& os, const Cell_t cell){
    if(cell.visited) os << Colour[0] << cell.value << Colour[2];
    else os << cell.value;
    return os;
}

std::ostream& operator<<(std::ostream& os, const Row_t& row){
    for(auto n : row) os << n;
    return os;
}

std::ostream& operator<<(std::ostream& os, const Grid_t& grid){
    os << "Grid(" << grid.size() << "x" << grid[0].size() << "):\n";
    for(auto r : grid){ os << r << std::endl; }
    return os;
}

std::ostream& operator<<(std::ostream& os, const Coor_t& coor){
    os << coor.first << "." << coor.second;
    return os;
}

Coor_l cardinal(Grid_t& grid, Coor_t spot){
    return {
        Coor_t{spot.first - 1, spot.second}, // up
        Coor_t{spot.first, spot.second + 1}, // right
        Coor_t{spot.first + 1, spot.second}, // down
        Coor_t{spot.first, spot.second - 1}, // left
    };
}

bool inGrid(Grid_t& g, Coor_t c){
    return c.first >= 0 && c.first < g.size()
            && c.second >= 0 && c.second < g[0].size();
}

void grid_setup(Grid_t& grid, Coor_l start, Coor_l end, std::istream& input){
    std::string line;
    int rid = 0;
    while(getline(input, line)){
        Row_t row;
        for(int cid = 0; cid < line.length(); ++cid) {
            if(line[cid] == '0') start.emplace_back(rid, cid);
            else if(line[cid] == '9') end.emplace_back(rid, cid);
            row.emplace_back(line[cid]-'0', false);
        }
        grid.push_back(row);
        ++rid;
    }
}

void soln(std::istream& input){
    Grid_t grid;
    Coor_l start, end;

    grid_setup(grid, start, end, input);
    std::cout << grid << "\n";

    int rows = grid.size(); int cols = grid[0].size();

}

void soln2(std::istream& input){

}

int main() {
    soln(std::cin);
    return 0;
}