#pragma once
#include <string>
#include <map>
#include <unordered_map>
#include <vector>

using namespace std;

class AdjacencyList {
private:
    map<string, float> page_rank;   // For the actual map
    unordered_map<string, vector<string>> page_adj_list;    // For to-from, so the adjacents
    unordered_map<string, int> page_odegrees;       // For from-to, so adj but they're out-degrees

    void print_page_rank();

public:
    AdjacencyList();
    void insert_edge(string from, string to);
    void simple_page_rank(int power_iterations);

    // These are for testing
    string get_page_rank_string();
    //string get_rank_with_precision(float x);
};