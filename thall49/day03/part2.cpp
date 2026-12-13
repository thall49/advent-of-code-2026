#include <print>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

void parse(std::vector<std::vector<char>> &grid, std::string fname) {
    std::fstream fin;
    fin.open(fname);

    std::string line;
    while (std::getline(fin, line)) {
        grid.emplace_back(line.begin(), line.end());
    }
}

bool check(const std::vector<std::vector<char>> &grid, const size_t &row, const size_t &col) {
    if (row >= grid.size()) {
        return false;
    }
    else if (col >= grid.size()) {
        return false;
    }
    
    return grid[row][col] == '#';
}

int search(const std::vector<std::vector<char>> &grid) {
    int count = 0;

    for (size_t i = 0; i < grid.size() - 1; ++i) {
        for (size_t j = 0; j < grid.size() - 1; ++j) {
            if (grid[i][j] != '#') {
                continue;
            }
            for (size_t k = i + 1; k < grid.size(); ++k) {
                for (size_t h = j; h < grid.size(); ++h) {
                    if (!check(grid, k, h)) {
                        continue;
                    }
                    
                    size_t row_offset = k - i;
                    size_t col_offset = h - j;

                    if (!check(grid, i - col_offset, j + row_offset)) {
                        continue;
                    }

                    else if (!check(grid, k - col_offset, j + row_offset)) {
                        continue;
                    }
                    std::println("({},{}), ({},{}), ({},{}), ({},{})",
                    i, j, k, h, i - col_offset, j + row_offset, k - col_offset, j + row_offset
                    );
                    count++;
                }
            }
        }
    }

    return count;
}  

int main(int argc, char** argv) {
    if (argc != 2) {
        std::print("Needs 2 args");
        return 1;
    }

    std::string fname(argv[1]);
    std::vector<std::vector<char>> grid;
    parse(grid, fname);

    int count = search(grid);

    std::println("Count {}", count);

    return 0;
}