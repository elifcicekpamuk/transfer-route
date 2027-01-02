#include "diagram.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

using State = pair<string,string>; // station and arriving line
struct Edge { State next; int minutes; };

int main(int argc, char** argv) {
    bool svg = argc == 5 && string(argv[4]) == "--svg";
    if (argc != 4 && !svg) {
        cerr << "Usage: route SOURCE TARGET TRANSFER_MINUTES [--svg] < network.txt\n";
        return 2;
    }
    int penalty;
    string extra;
    istringstream arg(argv[3]);
    if (!(arg >> penalty) || penalty < 0 || arg >> extra) return 2;
    map<string,vector<Edge>> graph;
    string row, a, b, line;
    int minutes;
    while (getline(cin,row)) {
        istringstream input(row);
        if (!(input >> a >> b >> line >> minutes) || minutes <= 0 || input >> extra) {
            cerr << "Invalid edge: " << row << '\n';
            return 2;
        }
        graph[a].push_back({{b,line},minutes});
        graph[b].push_back({{a,line},minutes});
    }
    State start{argv[1],""};
    if (!graph.count(start.first) || !graph.count(argv[2])) {
        cerr << "Unknown station\n";
        return 2;
    }
    using Item = pair<long long,State>;
    priority_queue<Item,vector<Item>,greater<Item>> pending;
    map<State,long long> best{{start,0}};
    map<State,State> parent;
    pending.push({0,start});
    while (!pending.empty()) {
        auto [cost,u] = pending.top();
        pending.pop();
        if (best.at(u) != cost) continue;
        if (u.first == argv[2]) {
            vector<State> path;
            for (State s=u; s!=start; s=parent.at(s)) path.push_back(s);
            reverse(path.begin(),path.end());
            if (svg) { diagram(start.first, path, cost, penalty); return 0; }
            cout << cost << " min | " << start.first;
            for (auto [station,service]: path) cout << " -" << service << "-> " << station;
            cout << '\n';
            return 0;
        }
        for (const auto& [v,time]: graph.at(u.first)) {
            bool change = !u.second.empty() && u.second != v.second;
            auto total = cost + time + (change ? penalty : 0);
            if (!best.count(v) || total < best.at(v)) {
                best[v] = total;
                parent[v] = u;
                pending.push({total,v});
            }
        }
    }
    cerr << "No route\n";
    return 1;
}
