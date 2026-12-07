#include <algorithm>
#include <bitset>
#include <cmath>
#include <chrono>
#include <deque>
#include <format>
#include <fstream>
#include <functional>
#include <array>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

#define ull unsigned long long int

ifstream fin("input.txt");
ofstream fout("output.txt");

pair<string, string> split_dash(string s){
    pair<string, string> output;
    bool dash_found = false;
    for(int i = 0; i < s.size(); i++){
        if(s[i] == '-'){
            dash_found = true;
            continue;
        }
        if(!dash_found){
            output.first += s[i];
        } else {
            output.second += s[i];
        }
    }
    return output;
}

vector<string> parse_neighbor_list(string s){
    vector<string> output;
    string temp;
    for(int i = 0; i < s.size(); i++){
        if(s[i] == ','){
            output.push_back(temp);
            temp.clear();
        } else {
            temp.push_back(s[i]);
        }
    }
    output.push_back(temp);
    return output;
}

vector<int> get_corners(unordered_map<int, vector<int>>& adj){
    vector<int> output;
    for(auto it: adj){
        if(it.second.size() == 2)
            output.push_back(it.first);
    }
    return output;
}

void bfs_till_the_middle_depth(unordered_map<int, vector<int>>& adj, int node, int depth, int depth_till_the_middle, unordered_map<int, int>& met_nodes_freq, unordered_map<int, bool>& vis){
    queue<pair<int, int>> q;
    q.push({node, depth});
    vis[node] = true;

    while(!q.empty()){
        pair<int, int> curr = q.front();
        q.pop();
        if(curr.second == depth_till_the_middle){
            met_nodes_freq[curr.first]++;
            continue;
        }
        
        for(auto neighbor: adj[curr.first]){
            if(!vis[neighbor]){
                vis[neighbor] = true;
                q.push({neighbor, curr.second + 1});
            }
        }
    }
}

vector<int> get_middle_edge_nodes(unordered_map<int, vector<int>>& adj, vector<int>& corners, int depth_till_the_middle){
    vector<int> output;
    for(int i = 0; i < corners.size() - 1; i++){
        for(int j = i + 1; j < corners.size(); j++){
            unordered_map<int, int> met_nodes_freq;
            unordered_map<int, bool> vis;
            bfs_till_the_middle_depth(adj, corners[i], 0, depth_till_the_middle, met_nodes_freq, vis);
            vis.clear();
            bfs_till_the_middle_depth(adj, corners[j], 0, depth_till_the_middle, met_nodes_freq, vis);
            for(auto it: met_nodes_freq){
                if(it.second == 2)
                    output.push_back(it.first);
            }
        }
    }
    return output;
}

int get_grid_middle_from_edge_middles(unordered_map<int, vector<int>>& adj, vector<int>& edge_middles, int depth_till_the_middle){
    unordered_map<int, int> met_nodes_freq;
    unordered_map<int, bool> vis;

    for(int i = 0; i < edge_middles.size(); i++){
        bfs_till_the_middle_depth(adj, edge_middles[i], 0, depth_till_the_middle, met_nodes_freq, vis);
        vis.clear();
    }
    // the middle is the only one that should appear 4 times
    for(auto it: met_nodes_freq){
        if(it.second == 4)
            return it.first;
    }
}

void solve() {
    string line;
    unordered_map<int, vector<int>> adj;

    while(fin >> line){
        pair<string, string> node_connections_strings = split_dash(line);
        vector<string> neighbor_list_strings = parse_neighbor_list(node_connections_strings.second);
        for(auto neighbor_string : neighbor_list_strings){
            adj[stoi(node_connections_strings.first)].push_back(stoi(neighbor_string));
            adj[stoi(neighbor_string)].push_back(stoi(node_connections_strings.first));
        }
    }
    vector<int> corners = get_corners(adj);
    int endge_length = sqrt(adj.size());
    int depth_till_the_middle = endge_length / 2;
    vector<int> middle_edge_nodes = get_middle_edge_nodes(adj, corners, depth_till_the_middle);
    int answer = get_grid_middle_from_edge_middles(adj, middle_edge_nodes, depth_till_the_middle);
    cout << answer << "\n";
}

int main() {
    ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

    auto start = chrono::steady_clock::now();
    solve();
    auto end = chrono::steady_clock::now();
    auto ms = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "\n\n" << "Runtime: " << ms << "ms\n\n";

    return 0;
}
