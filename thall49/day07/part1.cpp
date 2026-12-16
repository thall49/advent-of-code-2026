#include <print>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
using Point = std::pair<int, int>;

Point operator+(const Point left, const Point right) {
    return {left.first + right.first, left.second + right.second};
}

enum class Type {
    at,
    between,
    from,
};

struct Inst {
    std::string label;
    Type t;
    int x, y;
    std::string a, b;
};

class Map {
    public:
        Map(std::string);
        Point find_label(std::string);
    private:
        std::unordered_map<std::string, int> indices;
        std::vector<Inst> instructions;
        std::vector<bool> plotted;
};

Map::Map(std::string fname) {
    std::fstream fin;
    fin.open(fname);

    std::string line;
    while (std::getline(fin, line)) {
        if (line.find("from") != std::string::npos) {
            std::stringstream ss(line);
            std::string label, is, coords, from, point;
            ss >> label >> is >> coords >> from >> point;
            indices[label] = instructions.size();

            ss.clear();
            ss.str(coords);
            int x, y;
            std::getline(ss, line, ',');
            x = std::stoi(line);
            std::getline(ss, line);
            y = std::stoi(line);

            instructions.emplace_back(label, Type::from, x, y, point, "");
        }
        else if (line.find("at") != std::string::npos) {
            std::stringstream ss(line);
            std::string label, is, at, coords;
            ss >> label >> is >> at >> coords;
            indices[label] = instructions.size();

            ss.clear();
            ss.str(coords);
            int x, y;
            std::getline(ss, line, ',');
            x = std::stoi(line);
            std::getline(ss, line);
            y = std::stoi(line);

            instructions.emplace_back(label, Type::at, x, y, "", "");
        }
        else {
            std::stringstream ss(line);
            std::string label, is, between, one, plus, two;
            ss >> label >> is >> between >> one >> plus >> two;
            indices[label] = instructions.size();

            instructions.emplace_back(label, Type::between, 0, 0, one, two);
        }
    }
}

Point Map::find_label(std::string label) {
    int ind = indices[label];
    Inst instruction = instructions[ind];

    switch (instruction.t)
    {
    case Type::at: {
        return {instruction.x, instruction.y};
    }  
    case Type::between: {
        return {
            (find_label(instruction.a).first + find_label(instruction.b).first) / 2,
            (find_label(instruction.a).second + find_label(instruction.b).second) / 2
        };       
    }
    case Type::from: {
        return std::make_pair(instruction.x, instruction.y) + find_label(instructions[ind].a);
    }
    default:
        return {0, 0};
    }
}

int main(int argc, char**argv) {
    if (argc != 2) {
        std::print("Need 2 args");
    }

    std::string fname(argv[1]);
    Map m(fname);
    Point p = m.find_label("SHOVEL");
    std::println("Shovel is at: ({},{})", p.first, p.second);
}