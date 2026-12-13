#include <print>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

void parse(std::vector<std::string> &s, std::string fname) {
    std::fstream fin;
    fin.open(fname);

    std::string line;
    while (std::getline(fin, line)) {
        s.push_back(line);
    }
}

bool check(std::string sub, std::string super) {
    size_t k = sub.length();

    for (size_t i = 0; i < k; ++i) {
        for (size_t j = i + k; j < super.length(); j += k) {
            if (super[j] != sub[i] && super[j] != '?') {
                return false;
            }
        }
    }

    return true;
}

size_t search(const std::string &barcode) {
    std::vector<size_t> indices;
    indices.reserve(barcode.length());
    for (size_t k = 1; k < barcode.length() + 1; ++k) {
        std::string sub = barcode.substr(0, k);

        for (size_t i = 0; i < sub.length(); ++i) {
            if (sub[i] == '?') {
                indices.push_back(i);
            }
        }

        for (const size_t &ind : indices) {
            for (size_t j = ind + k; j < barcode.length(); j += k) {
                if (barcode[j] != '?') {
                    sub[ind] = barcode[j];
                    break;
                }
            }
        }

        if (check(sub, barcode)) {
            return k;
        }

        indices.clear();
    }

    return barcode.length();
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::print("Needs 2 args");
        return 1;
    }

    std::string fname(argv[1]);
    std::vector<std::string> barcodes;
    parse(barcodes, fname);

    size_t insts = 0;
    for (const std::string &bc : barcodes) {
        insts += search(bc);
    }

    std::println("Instructions: {}", insts);

    return 0;
}