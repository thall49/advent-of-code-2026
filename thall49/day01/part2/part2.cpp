#include <print>
#include <vector>
#include <unordered_map>
#include <string>
#include <fstream>
#include <algorithm>

void parse(std::vector<int> &vals, std::string fname) {
    std::fstream fin;
    fin.open(fname);

    std::string line;
    while (getline(fin, line)) {
        vals.push_back(std::stoi(line));
    }
}

int main(int argc, char**argv) {
    if (argc != 2) {
        std::println("Usage: ./part[] fname");
        return 1;
    }
    std::string fname = std::string(argv[1]);
    std::vector<int> vals;
    parse(vals, fname);


    std::unordered_map<int, int> counts;
    for (const int &val : vals) {
        counts[val]++;
    }

    std::vector<std::pair<int, int>> pairs(counts.begin(), counts.end());
    std::partial_sort(pairs.begin(), pairs.begin() + 3, pairs.end(),
        [](const auto a, const auto b) {
            return a.second < b.second;
        } 
    );

    int prod = 1;
    for (int i = 0; i < 3; i++) {
        prod *= pairs[i].first;
    }

    std::println("{}", prod);

    return 0;
}



