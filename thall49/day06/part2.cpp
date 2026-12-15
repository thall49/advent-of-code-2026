#include <print>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <limits>
#include <Eigen/Dense>
using Point = std::pair<int, int>;

class Graph {
    public:
        Graph(std::string);
        void get_coords(int);
    private:
        void make_coords();
        int get_distance(int, int);
        std::vector<std::vector<int>> adjacency_list;
        std::vector<Point> coords;
        std::vector<int> corners;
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

    for (size_t i = 0; i < adjacency_list.size(); ++i) {
        if (adjacency_list[i].size() == 2) {
            corners.push_back(i);
        }
    }

    coords.resize(adjacency_list.size(), {-1, -1});
    make_coords();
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

void Graph::make_coords() {
    int c1 = corners[0];
    int min_d = std::numeric_limits<int>::max();
    int c2 = -1;

    for (size_t i = 1; i < corners.size(); ++i) {
        int dist = get_distance(c1, corners[i]);
        if (dist <= min_d) {
            c2 = corners[i];
            min_d = dist;
        }
    }

    for (size_t i = 0; i < adjacency_list.size(); ++i) {
        int d1 = get_distance(c1, i);
        int d2 = get_distance(c2, i);

        coords[i].first = (d1 - d2 + min_d) / 2;
        coords[i].second =  d1 - coords[i].first;
    }
}

void Graph::get_coords(int target) {
    auto [x1, y1] = coords[0];
    auto [x2, y2] = coords[1];
    auto [x3, y3] = coords[2];
    
    Eigen::Matrix3d X;
    X << x1, x2, x3,
         y1, y2, y3,
         1,   1,  1;

    Eigen::MatrixXd Y(2, 3);
    Y << 47, 29, 56,
         30, 59, 35;

    auto [x, y] = coords[target - 1];
    Eigen::Vector3d z;
    z << x, y , 1;

    Eigen::MatrixXd Ab(2, 3); 
    Ab = Y * X.inverse();

    std::println("Point {}", Ab * z);
}


int main(int argc, char** argv) {
    if (argc != 2) {
        std::print("Needs 2 args");
        return 1;
    }

    std::string fname(argv[1]);
    Graph g(fname);
    g.get_coords(2026);

    return 0;
}