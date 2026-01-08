#include <vector>
#include <map>
#include <string>
#include <utility> 
#include <set>
#include <deque>
#include <iostream>
using namespace std;

map<string, vector<string>> createGraph(
    const vector<string>& projects,
    const vector<pair<string, string>>& dependencies
);
void topologicalSortUtil(
const string& vertex,
    const map<string, vector<string>>& graph,
    set<string>& visited,
    deque<string>& stack
);
deque<string> findBuildOrder(const map<string, vector<string>>& graph);

int main(){
    vector<string> projects {"a", "b", "c", "d", "e", "f"};
    vector<pair<string, string>> dependencies {
        {"a", "d"},
        {"f", "b"},
        {"b", "d"},
        {"f", "a"},
        {"d", "c"}
    };
    auto my_graph =  createGraph(projects, dependencies);
    auto order = findBuildOrder(my_graph);
    for (string& node : order){cout << node << endl;}
    return 0;
}
map<string, vector<string>> createGraph(const vector<string>& projects,
     const vector<pair<string, string>> &dependencies){
    map<string, vector<string>> projectGraph;
    for (const string& project : projects){
        projectGraph[project] = vector<string>{};
    }
    for (const auto& pairs : dependencies){
        projectGraph[pairs.first].push_back(pairs.second);
    }
    return projectGraph;
}
deque<string> findBuildOrder(const map<string, vector<string>>& graph){
    set<string> visited;
    deque<string> stack;
    for (const auto& pairs : graph){
        topologicalSortUtil(pairs.first, graph, visited, stack);
    }
    return stack;
}

void topologicalSortUtil(
    const string& vertex,
    const map<string, vector<string>>& graph,
    set<string>& visited,
    deque<string>& stack){
        if (visited.find(vertex) != visited.end()){return;}
        visited.insert(vertex);
        for (auto it{graph.at(vertex).cbegin()}; it!= graph.at(vertex).cend(); ++it){
            topologicalSortUtil(*it, graph, visited, stack);
        }
        stack.push_front(vertex);
}


