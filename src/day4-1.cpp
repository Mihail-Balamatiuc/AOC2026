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

bool expand(string& line, char letter, int batch_size, vector<int>& letter_pos){
    for(int i = 0; i < letter_pos.size(); i++){
        int left = letter_pos[i] - batch_size;
        int right = letter_pos[i] + batch_size;
        while(left >= 0 || right < line.size()){
            if(left >= 0){
                if(line[left] != letter && line[left] != '?')
                    return false;
            }
            if(right < line.size()){
                if(line[right] != letter && line[right] != '?')
                    return false;
            }
            left -= batch_size;
            right += batch_size;
        }
    }
    return true;
}

void solve() {
    string line;
    int answer = 0;
    while(fin >> line){
        unordered_map<char, vector<int>> letter_pos;

        for(int i = 0; i < line.size(); i++)
            if(line[i] != '?')
                letter_pos[line[i]].push_back(i);

        if(!letter_pos.size() || letter_pos.size() == 1){
            answer++;
            continue;
        }
        int min_size = letter_pos.size();

        while(true){
            bool valid = true;
            for(auto it: letter_pos){
                if(!expand(line, it.first, min_size, it.second)){
                    valid = false;
                    break;
                }
            }
            
            if(valid)
                break;
            else
                min_size++;
        }
        answer += min_size;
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
