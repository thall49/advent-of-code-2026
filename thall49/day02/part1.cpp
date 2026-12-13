#include <print>
#include <fstream>
#include <string>
#include <unordered_map>

void parse(std::string &line, std::string fname) {
    std::fstream fin;
    fin.open(fname);

    std::getline(fin, line);
}

int sub(int a, int b, int mod=6) {
    return ((a - b) % mod + mod) % mod;
}

int main(int argc, char**argv) {
    if (argc != 2) {
        std::print("Need 2 args");
    }

    std::string fname(argv[1]);
    std::string ipt;
    parse(ipt, fname);

    std::unordered_map<char, int> lookup = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    int dist = 0;
    int curr = 0;
    for (const char& c : ipt) {
        if (lookup[c] == curr) {
            dist += 6;
        }
        else {
            dist += sub(lookup[c], curr);
        }
        curr = lookup[c];
    }

    std::println("Distance {}", dist);

    return 0;
}