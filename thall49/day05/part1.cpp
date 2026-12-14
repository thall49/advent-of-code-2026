#include <print>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <optional>
#include <utility>
#include <array>
#include <algorithm>
#include <set>
#include <numeric>

const std::array<std::string, 6> names = {"bksp","oct", "add", "mult", "div", "replace"};

enum class Operation {
    bksp,
    oct,
    add,
    mult,
    div,
    replace
};

struct Button {
    Operation op;
    std::optional<int> val;
    std::optional<int> rep;
    int press(int) const;
};

int Button::press(int value) const {
    switch (op)
    {
    case Operation::add: {
        std::string val_s = std::to_string(value);
        val_s += (static_cast<char>('0' + *val));
        return std::stoi(val_s);
    }     
    case Operation::replace: {
        std::string val_s = std::to_string(value);
        std::ranges::replace(val_s, static_cast<char>('0' + *val), static_cast<char>('0' + *rep));
        return std::stoi(val_s);
    }
    case Operation::div: 
        return value / *val;
    case Operation::mult:
        return value * *val;
    case Operation::oct: {
        std::ostringstream oss;
        oss << std::oct << value;          // Formats 64 as the string "100"
        return std::stoi(oss.str());
    }
    case Operation::bksp: {
        std::string val_s = std::to_string(value);
        if (val_s.length() <= 1) {
            return 0;
        }
        val_s.pop_back();
        return std::stoi(val_s);
    }
    default:
        return 0;
    }
}

class Microwave {
    public:
        Microwave(std::string);
        int count();
        void print();
    private:
        void explore(int, int);
        std::vector<Button> buttons;
        std::set<int> attained;
};

Microwave::Microwave(std::string fname) {
    std::fstream fin;
    fin.open(fname);

    std::string line;
    size_t ind;
    while (std::getline(fin, line, ' ')) {
        line = line.substr(1, line.size() - 2);
        
        if (line[0] == 'b') {
            buttons.emplace_back(Operation::bksp, std::nullopt, std::nullopt);
        }
        else if (line[0] == 'o') {
            buttons.emplace_back(Operation::oct, std::nullopt, std::nullopt);
        }
        else if (line[0] == '*') {
            buttons.emplace_back(Operation::mult, std::stoi(line.substr(1, line.length() - 1)), std::nullopt);
        }
        else if (line[0] == '/') {
            buttons.emplace_back(Operation::div, std::stoi(line.substr(1, line.length() - 1)), std::nullopt);            
        }
        else if ((ind = line.find('>')) != std::string::npos) {
            buttons.emplace_back(Operation::replace, std::stoi(line.substr(0, ind - 1)), std::stoi(line.substr(ind + 1)));
        }
        else {
            buttons.emplace_back(Operation::add, std::stoi(line), std::nullopt);
        }
    }
}

void Microwave::explore(int value, int presses) {
    if (presses == 3) {
        attained.insert(value);
        return;
    }

    for (const Button& b : buttons) {
        int next = b.press(value);
        attained.insert(next);
        explore(next, presses + 1);
    }
}

int Microwave::count() {
    explore(0, 0);
    
    return std::accumulate(attained.begin(), attained.end(), 0);
}

void Microwave::print() {
    for (const Button &b : buttons) {
        std::print("{} ", names[std::to_underlying(b.op)]);
        if (b.val.has_value()) {
            std::print("{} ", *b.val);
        }
        if (b.rep.has_value()) {
            std::print("{} ", *b.rep);
        }
        std::println();
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::print("Needs 2 args");
        return 1;
    }

    std::string fname(argv[1]);

    Microwave mic(fname);
    std::println("Count {}", mic.count());

    return 0;
}