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
    int count = 0;
    for(int step = 1; col + step < lines[0].size() && row + step < lines.size(); step++){
        if(lines[row][col + step] == '#' && lines[row + step][col] == '#' && lines[row + step][col + step] == '#'){
            count++;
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
            if(lines[i][j] == '#'){
                answer += check_square(lines, i, j);
            }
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
