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

int search_n(const std::vector<std::vector<char>> &grid, const int &n) {
    int count = 0;

    for (size_t i = 0; i + n - 1 < grid.size(); ++i) {
        for (size_t j = 0; j + n - 1 < grid[i].size(); ++j) {
            if (grid[i][j] != '#') {
                continue;
            }
            else if (grid[i][j + n - 1] != '#') {
                continue;
            }
            else if (grid[i + n - 1][j] != '#') {
                continue;
            }
            else if (grid[i + n - 1][j + n - 1] != '#') {
                continue;
            }
            else {
                count++;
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

    int count = 0;
    for (size_t n = 2; n <= grid.size(); ++n) {
        count += search_n(grid, n);
    }

    std::println("Count {}", count);

    return 0;
}