#include <iostream>
#include <sstream>
#include "AdjacencyList.h"

#include <iomanip>
using namespace std;


// Constructor -- nothing to init until other functions are ran
AdjacencyList::AdjacencyList() = default;

// Inserts two edges and connects them
void AdjacencyList::insert_edge(string from, string to) {
    page_adj_list[to].push_back(from);
    page_odegrees[from]++;

    // In case something only has indegrees
    if (page_adj_list.find(from) == page_adj_list.end()) {
        page_adj_list[from] = {};
    }
}

// Helper for printing everything to console from inside the main page rank func
void AdjacencyList::print_page_rank() {
    for (auto i : page_rank) {
        cout << i.first << " ";
        cout << fixed << setprecision(2) << i.second << endl;
    }
}


// Main functionality of the simplified page rank
void AdjacencyList::simple_page_rank(int power_iterations) {
    // Inits r(t) to 1/|V|, step two in algorithm
    for (auto i : page_adj_list) {
        page_rank[i.first] = 1.0f / (float) page_adj_list.size();
    }

    // Now we can go on to the actual page rank algorithm
    for (int i = 1; i < power_iterations; i++) {
        // This temp var is needed because we work with page_rank indexes while also changing them
        map<string, float> temp = page_rank;

        // Updates each page's rank
        for (auto j : page_adj_list) {
            float sum = 0.0f;   // sum in given eq
            for (auto k : j.second) {
                float page_odegree = (float) page_odegrees.find(k)->second;
                sum += page_rank[k] * (1.0f / page_odegree);
            }
            temp[j.first] = sum;
        }

        // Done for current power iter., now actually save our new page ranks
        page_rank = temp;
    }

    // Output
    this->print_page_rank();
}


// These functions are for testing purposes in test.cpp
string AdjacencyList::get_page_rank_string() {
    string output = "";
    for (auto i : page_rank) {
        output += i.first + " ";

        ostringstream oss;
        oss << fixed << setprecision(2) << i.second;
        output += oss.str() + "\n";
    }
    return output;
}