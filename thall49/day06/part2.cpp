#include <print>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <cmath>
using Point = std::pair<int, int>;

class Graph {
    public:
        Graph(std::string);
        Point find_postition(int);
    private:
        int get_distance(int, int);
        std::vector<std::vector<int>> adjacency_list;
};

Graph::Graph(std::string fname) {
    std::fstream fin;
    fin.open(fname);

    std::string line;
    while (std::getline(fin, line)) {
        size_t dash = line.find('-');
        int node = stoi(line.substr(0, dash)) - 1;
        std::stringstream s(line.substr(dash + 1));
        std::string token;
        while (std::getline(s, token, ',')) {
            int vert = std::stoi(token) - 1;

            size_t size_needed = std::max(node, vert) + 1;
            if (adjacency_list.size() < size_needed) {
                adjacency_list.resize(size_needed);
            }
            adjacency_list[node].push_back(vert);
            adjacency_list[vert].push_back(node);
        }
    }
}

int Graph::get_distance(int start, int target) {
    if (start == target) {
        return 0;
    }

    std::vector<int> dist(adjacency_list.size(), -1);
    std::queue<int> q;  

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        for (int nbor : adjacency_list[node]) {
            if (dist[nbor] == -1) {
                dist[nbor] = dist[node] + 1;

                if (nbor == target) {
                    return dist[nbor];
                }
                q.push(nbor);
            }       
        }
    }

    return -1;
}

Point Graph::find_postition(int target) {
    std::set<Point> poss_1;
    std::set<Point> poss_2;
    std::set<Point> poss_3;

    int one = get_distance(0, target - 1);
    int two = get_distance(1, target - 1);
    int three = get_distance(2, target - 1);


    for (int dx = -one; dx <= one; ++dx) {
        int dy = one - std::abs(dx);

        poss_1.insert({47 + dx, 30 + dy});
        poss_1.insert({47 + dx, 30 - dy});
    }

    for (int dx = -two; dx <= two; ++dx) {
        int dy = two - std::abs(dx);

        poss_2.insert({29 + dx, 59 + dy});
        poss_2.insert({29 + dx, 59 - dy});
    }

    for (int dx = -three; dx <= three; ++dx) {
        int dy = three - std::abs(dx);

        poss_3.insert({56 + dx, 35 + dy});
        poss_3.insert({56 + dx, 35 - dy});
    }


    std::set<Point> result1, result2;
    std::set_intersection(
        poss_1.begin(), poss_1.end(),
        poss_2.begin(), poss_2.end(),
        std::inserter(result1, result1.begin())
    );
    std::set_intersection(
        result1.begin(), result1.end(),
        poss_3.begin(), poss_3.end(),
        std::inserter(result2, result2.begin())
    );

    std::println("{} options", result2.size());
    return *result2.begin();
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::print("Needs 2 args");
        return 1;
    }

    std::string fname(argv[1]);
    Graph g(fname);

    auto ans = g.find_postition(2026);
    std::println("Position: ({},{})", ans.first, ans.second);

    return 0;
}