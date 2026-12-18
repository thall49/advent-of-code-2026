#include <print>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>

class Password {
    public:
        Password(std::string);
        std::string get_password();
    private:
        void extend_seed();
        std::string seed;
        size_t start, len;
};

Password::Password(std::string fname) {
    std::fstream fin;
    fin.open(fname);
    std::string line, first, second;

    std::getline(fin, line);
    std::stringstream ss(line);
    std::getline(ss, first, ' ');
    std::getline(ss, second);
    seed = second;

    std::getline(fin, line);
    ss.clear();
    ss.str(line);
    std::getline(ss, first, ':');
    std::getline(ss, second);
    start = std::stoi(second);

    std::getline(fin, line);
    ss.clear();
    ss.str(line);
    std::getline(ss, first, ':');
    std::getline(ss, second);
    len = std::stoi(second);
}

void Password::extend_seed() {
    int step = 1;
    while (seed.length() < start + len) {
        std::string add = seed.substr(step - 1, step);
        seed.append(add.rbegin(), add.rend());
        ++step;
    }
}

std::string Password::get_password() {
    extend_seed();

    return seed.substr(start - 1, len);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::println("Need 2 args");
        return 1;
    }

    std::string fname(argv[1]);
    Password p(fname);
    std::string pass = p.get_password();
    std::println("Pass is {}", pass);
}