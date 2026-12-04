#include <algorithm>
#include <bitset>
#include <cmath>
#include <deque>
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

int check_square(vector<string> &lines, int row, int col){
    if(lines[row][col] != '#')
        return 0;
    
    int count = 0;
    for(int step = 1; col + step < lines[0].size() && row + step < lines.size(); step++){
        count += (lines[row][col] == '#' && lines[row][col + step] == '#' && lines[row + step][col] == '#' && lines[row + step][col + step] == '#');
    }
    return count;
}

ull check_tilted_square(vector<string> &lines, int row, int col){
    int count = 0;
    for(int step = 0; col + step < lines[0].size() && row + step < lines.size(); step++){
        pair<int, int> top_left = {row, col + 1};
        pair<int, int> top_right = {row + 1, col + step};
        pair<int, int> bottom_left = {row + step - 1, col};
        pair<int, int> bottom_right = {row + step, col + step - 1};

        while(bottom_left.first > row){
            count += (lines[top_left.first][top_left.second] == '#' &&
                        lines[top_right.first][top_right.second] == '#' &&
                        lines[bottom_left.first][bottom_left.second] == '#' &&
                        lines[bottom_right.first][bottom_right.second] == '#');

            ++top_left.second;
            ++top_right.first;
            --bottom_left.first;
            --bottom_right.second;
        }
    }
    return count;
}

void solve() {
    string line;
    vector<string> lines;
    while(fin >> line) 
        lines.push_back(line);

    int answer = 0;
    for(int i = 0; i < lines.size(); i++){
        for(int j = 0; j < lines[i].size(); j++){
            answer += check_square(lines, i, j);
            answer += check_tilted_square(lines, i, j);
        }
    }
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
