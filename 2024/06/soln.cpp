#include <iostream>
#include <bits/stdc++.h>

using Row_t = std::vector<char>;
using Grid_t = std::vector<Row_t>;
using Coor_t = std::pair<int, int>;

                              // up right down left
std::array<Coor_t, 4> dirs = {Coor_t{-1, 0}, Coor_t{0, 1},
                              Coor_t{1, 0}, Coor_t{0, -1}};

std::ostream& operator<<(std::ostream& os, const Row_t& row){
    for(auto n : row) os << n;
    return os;
}

std::ostream& operator<<(std::ostream& os, const Grid_t& grid){
    os << "Grid(" << grid.size() << "x" << grid[0].size() << "):\n";
    for(auto r : grid){ os << r << std::endl; }
    return os;
}

bool inGrid(Grid_t& g, Coor_t c){
    return c.first >= 0 && c.first < g.size()
            && c.second >= 0 && c.second < g[0].size();
}

bool loop(Grid_t& grid, Coor_t obstacle, Coor_t guard){
    grid[obstacle.first][obstacle.second] = '#';

    int c = 0, i = 0;
    Coor_t dir = dirs[i];
    while(c < 10000 ){
        guard = {guard.first + dir.first, guard.second + dir.second};
        if( !inGrid(grid, guard) ) return false;

        char space = grid[guard.first][guard.second];
        if( space == '#' ){
            guard = {guard.first - dir.first, guard.second - dir.second};
            dir = dirs[++i%4];
        }
        ++c;
    }
    return true;
}

void soln(std::istream& input){
    std::string line;
    Grid_t grid;

    Coor_t guard;
    int r = 0;
    while(getline(input, line)){
        Row_t row = {line.begin(), line.end()};
        auto f = std::find(row.begin(), row.end(), '^');
        if(f != row.end() ) {
            guard.first = r;
            guard.second = std::distance(row.begin(), f);
        }
        row[guard.second] = 'X';
        grid.push_back({line.begin(), line.end()});
        ++r;
    }
    std::cout << grid << "\n";

    int i = 0;
    int count = 1;
    Coor_t dir = dirs[i]; // up
    while( 1 ){
        guard = {guard.first + dir.first, guard.second + dir.second};
        if( !inGrid(grid, guard) ) break;

        char space = grid[guard.first][guard.second];
        if( space == '#' ){
            // step back
            guard = {guard.first - dir.first, guard.second - dir.second};
            // turn
            dir = dirs[++i%4];
        } else if( space == '.' ){
            ++count;
            grid[guard.first][guard.second] = 'X';
        }
    }
    std::cout << grid << "\nSpots: " << count << "\n";
}

void soln2(std::istream& input){
    std::string line;
    Grid_t grid;

    Coor_t guard;
    int r = 0;
    while(getline(input, line)){
        Row_t row = {line.begin(), line.end()};
        auto f = std::find(row.begin(), row.end(), '^');
        if(f != row.end() ) {
            guard.first = r;
            guard.second = std::distance(row.begin(), f);
        }
        grid.push_back({line.begin(), line.end()});
        ++r;
    }
    std::cout << grid << "\n";

    int i = 0;
    Coor_t dir = dirs[i]; // up
    Coor_t start = guard;
    std::set<Coor_t> path;
    while( 1 ){
        guard = {guard.first + dir.first, guard.second + dir.second};
        if( !inGrid(grid, guard) ) break;

        path.insert(guard);
        char space = grid[guard.first][guard.second];
        if( space == '#' ){
            guard = {guard.first - dir.first, guard.second - dir.second};
            dir = dirs[++i%4];
            grid[guard.first][guard.second] = '+';
        } else if( space == '.' ){
            char x = (i%4 == 0 || i%4 == 2)? '|':'-';
            grid[guard.first][guard.second] = x;
        } else if( space != '^' ){
            grid[guard.first][guard.second] = '+';
        }
    }

    int count = 0;
    for(Coor_t p : path ){
        char c = grid[p.first][p.second];
        if(loop(grid, p, start)){
            ++count;
            grid[p.first][p.second] = 'O';
        } else grid[p.first][p.second] = c;

    }
    // std::cout << grid << "\n";
    std::cout << "Spots: " << count << std::endl;
}

int main() {
    soln2(std::cin);
    return 0;
}