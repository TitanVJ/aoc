#include <iostream>
#include <bits/stdc++.h>

struct File {
    int fid; // file id
    int block_start; // index in the memory of starting block
    int block_size;
    std::string value;
};
using File_t = struct File;

std::ostream& operator<<(std::ostream& os, const std::vector<std::string> data){
    for(std::string str : data) os << str;
    return os;
}

std::ostream& operator<<(std::ostream& os, const File_t file){
    os << "{fid: " << std::to_string(file.fid)
        << ", block_start: " << std::to_string(file.block_start)
        << ", block_size: " << std::to_string(file.block_size)
        << ", value: " << file.value << "}";
    return os;
}

std::ostream& operator<<(std::ostream& os, const std::vector<File_t> data){
    for(File_t f : data) os << f.value;
    return os;
}

std::ostream& operator<<(std::ostream& os, const std::vector<int> data){
    for(int value : data) os << value << " ";
    return os;
}

unsigned long long checksum(std::vector<std::string>& blocks){
    int i = 0;
    unsigned long long sum = 0;
    while(blocks[i] != "."){
        sum += i * std::stoi(blocks[i]);
        ++i;
    }
    return sum;
}

unsigned long long checksum(std::vector<File_t>& blocks){
    int i = 0;
    unsigned long long sum = 0;
    for(File_t f : blocks){
        if(f.value != ".") sum += i * std::stoi(f.value);
        ++i;
    }
    return sum;
}

void defrag(std::vector<std::string>& blocks,
            std::vector<int>& free, std::vector<int> files) {
    auto free_ptr = free.begin(); auto file_ptr = files.rbegin();
    while(free_ptr != free.end()){
        if(*free_ptr >= *file_ptr) break;
        std::swap(blocks[*free_ptr], blocks[*file_ptr]);
        ++free_ptr; ++file_ptr;
    }
}

void soln(std::istream& input){
    std::string line;
    getline(input, line);

    // disk map -> block rep 11..22...etc
    bool file = true;
    int fid = 0;
    int index = 0;
    std::vector<std::string> blocks;
    std::vector<int> files, free;
    // expand blocks
    for(auto c : line ) {
        int count = c - '0'; // block size
        int lim = index + count;

        auto insert = [&blocks, &index]
                      (int count, std::string value, std::vector<int>& v){
            int lim = index + count;
            blocks.insert(blocks.end(), count, value);
            for(; index < lim; ++index) v.push_back(index);
        };
        std::string value = (file)? std::to_string(fid++) : ".";
        std::vector<int>& v = (file)? files:free;
        insert(count, value, v);
        file = !file;
    }
    std::cout << "files: " << files << "\n\n";
    defrag(blocks, free, files);
    std::cout << "Checksum: " << checksum(blocks) << std::endl;
}

void soln2(std::istream& input){
    std::string line;
    getline(input, line);

    // disk map -> block rep 11..22...etc
    bool file = true;
    int fid = 0;
    int index = 0;
    std::vector<File_t> blocks;
    std::vector<int> files, free;
    // key: block size value: indices of blocks of n wide free space

    // expand blocks
    for(char c : line ) {
        int count = c - '0'; // block size
        if(count != 0) {
            File_t f;
            f.block_start = index;
            f.block_size = count;
            if(file){
                f.fid = fid++;
                f.value = std::to_string(f.fid);
                files.push_back(index);
            } else {
                f.value = ".";
                free.push_back(index);
            }
            blocks.insert(blocks.end(), f.block_size, f);
            index += f.block_size;
        }
        file = !file;
    }
    // std::cout << "Blocks: " << blocks << std::endl;

    // new defrag:
    auto fptr = files.rbegin();
    while(fptr != files.rend()){
        File_t f = blocks[*fptr];
        int bsize = f.block_size;
        auto frblk = std::find_if(free.begin(), free.end(),
                                  [&blocks, bsize](const int a){
                                    return blocks[a].block_size >= bsize; });
        if( frblk != free.end() ){
            // swap
            File_t fr_block = blocks[*frblk];
            int i = f.block_start; int j = fr_block.block_start;
            int c = f.block_size + f.block_start;
            for(; i < c; ++i, ++j){
                // keep swapping until file is done
                if(j>=i) break;
                std::swap(blocks[i], blocks[j]);
            }
            // update free
            int a = fr_block.block_start + fr_block.block_size;
            if( j < a){
                blocks[j].block_size = abs(j - a);
                blocks[j].block_start = j;
                *frblk = j;
            } else {
                free.erase(frblk);
            }
        }// else skip this file
        ++fptr;
    }
    // std::cout << "Blocks: " << blocks << std::endl;
    std::cout << "Checksum: " << checksum(blocks) << std::endl;
}

int main() {
    soln2(std::cin);
    return 0;
}