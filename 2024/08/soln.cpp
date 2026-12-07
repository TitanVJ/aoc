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

std::ostream& operator<<(std::ostream& os, const Coor_t& coor){
    os << coor.first << "." << coor.second;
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


void soln(std::istream& input){
    std::string line;
    Grid_t grid;

    while(getline(input, line)){ grid.push_back({line.begin(), line.end()}); }
    std::cout << grid << "\n";

    int rows = grid.size(); int cols = grid[0].size();
    std::unordered_map<char, std::vector<Coor_t>> map;
    for(int row = 0; row < rows; ++row){
        for(int col = 0; col < cols; ++col){
            char cell = grid[row][col];
            if(cell != '.'){
                map[cell].emplace_back(row, col);
            }
        }
    }

    std::set<Coor_t> antis;
    for(auto kv : map){
        std::vector<Coor_t> coors = kv.second;

        for(int i = 0; i < coors.size()-1; ++i){
            Coor_t a = coors[i];
            for(int j = i+1; j < coors.size(); ++j){
                Coor_t b= coors[j];
                Coor_t a2b{a.first - b.first, a.second - b.second};
                Coor_t c = Coor_t{a.first + a2b.first, a.second + a2b.second};
                Coor_t d = Coor_t{b.first - a2b.first, b.second - a2b.second};
                if(inGrid(grid, c)) antis.insert(c);
                if(inGrid(grid, d)) antis.insert(d);
            }
        }
    }

    std::cout << "After:\n";
    for(auto c: antis){
        if(grid[c.first][c.second] == '.') grid[c.first][c.second] = '#';
    }
    std::cout << grid << "\nNumber of Antinodes: " << antis.size() << std::endl;
}

void soln2(std::istream& input){
    std::string line;
    Grid_t grid;

    while(getline(input, line)){ grid.push_back({line.begin(), line.end()}); }
    std::cout << grid << "\n";

    int rows = grid.size(); int cols = grid[0].size();
    std::unordered_map<char, std::vector<Coor_t>> map;
    for(int row = 0; row < rows; ++row){
        for(int col = 0; col < cols; ++col){
            char cell = grid[row][col];
            if(cell != '.'){
                map[cell].emplace_back(row, col);
            }
        }
    }

    std::set<Coor_t> antis;
    for(auto kv : map){
        std::vector<Coor_t> coors = kv.second;

        for(int i = 0; i < coors.size()-1; ++i){
            Coor_t a = coors[i];
            for(int j = i+1; j < coors.size(); ++j){
                Coor_t b= coors[j];
                antis.insert(a); antis.insert(b);
                Coor_t a2b{a.first - b.first, a.second - b.second};
                Coor_t c = Coor_t{a.first + a2b.first, a.second + a2b.second};
                Coor_t d = Coor_t{b.first - a2b.first, b.second - a2b.second};

                auto find_antis = [&grid, &antis, &map, a2b](Coor_t x, bool plus){
                    while(1){
                        if(!inGrid(grid, x)) break;
                        char ch = grid[x.first][x.second];
                        if(ch == '.' || map[ch].size() > 1) antis.insert(x);
                        if(plus) x = Coor_t{x.first + a2b.first, x.second + a2b.second};
                        else x = Coor_t{x.first - a2b.first, x.second - a2b.second};
                    }
                };
                find_antis(c, true); find_antis(d, false);
            }
        }
    }
    std::cout << "After:\n" << grid
              << "\nNumber of Antinodes: " << antis.size() << std::endl;

}

int main() {
    soln2(std::cin);
    return 0;
}