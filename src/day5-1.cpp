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

string remove_square_brackets(string& s){
    string output;
    for(int i = 1; i < s.size() - 1; i++)
        output += s[i];
    return output;
}

bool check_arrow(string& s){
    for(auto it: s)
        if(it == '-')
            return true;
    return false;
}

int get_nr_from_operation(string& s){
    int output = 0;
    for(auto it: s){
        if(isdigit(it)){
            output *= 10;
            output += (it - '0');
        }
    }
    return output;
}

// not specified but seems it's digits not numbers
void replace_digits(string& s, char current_char, char new_char){
    for(int i = 0; i < s.size(); i++){
        if(s[i] == current_char){
            s[i] = new_char;
        }
    }
}

void apply_operation(int& nr, string operation){
    if(operation[0] == 'b'){
        if(nr < 10)
            nr = 0;
        else
            nr /= 10;
        return;
    }
    if(operation[0] == 'o'){
        nr = stoi(format("{:o}", nr));
        return;
    }
    if(operation[0] == '/'){
        nr /= get_nr_from_operation(operation);
        return;
    }
    if(operation[0] == '*'){
        nr *= get_nr_from_operation(operation);
        return;
    }
    if(check_arrow(operation)){
        char left = operation[0];
        char right = operation[3];
        string nr_string = to_string(nr);
        replace_digits(nr_string, left, right);
        nr = stoi(nr_string);
        return;
    }
    nr *= 10;
    nr += stoi(operation);
}

void solve() {
    string line;
    vector<string> operations;

    while(fin >> line){
        // Didn't check for duplicate operations because altho not specified the operations are distinct
        operations.push_back(remove_square_brackets(line));
    }
    set<int> possible_results;
    // Didn't check the array size bc although it's not specified seems there's always minimum 3 operations =)
    // single press
    for(int i = 0; i < operations.size(); i++){
        int nr = 0;
        apply_operation(nr, operations[i]);
        possible_results.insert(nr);
    }
    // double press
    for(int i = 0; i < operations.size(); i++){
        for(int j = 0; j < operations.size(); j++){
            int nr = 0;
            apply_operation(nr, operations[i]);
            apply_operation(nr, operations[j]);
            possible_results.insert(nr);
        }
    }
    // triple press
    for(int i = 0; i < operations.size(); i++){
        for(int j = 0; j < operations.size(); j++){
            for(int k = 0; k < operations.size(); k++){
                int nr = 0;
                apply_operation(nr, operations[i]);
                apply_operation(nr, operations[j]);
                apply_operation(nr, operations[k]);
                possible_results.insert(nr);
            }
        }
    }
    int answer = 0;
    for(auto it: possible_results){
        answer += it;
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
