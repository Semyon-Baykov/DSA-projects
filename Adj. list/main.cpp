#include <iostream>
#include "AdjacencyList.h"

using namespace std;


/*
 *
 * The general structure (input collection and AdjList class skeleton) were taken from the example template.
 *
 * The setprecision logic was given by the FAQ sheet with the following link:
 * https://stackoverflow.com/questions/22515592/how-to-use-setprecision-in-c
 *
 * One of the test cases in test.cpp was taken from the random generator on:
 * https://chasemooncheese.github.io/Project2Tester/
 *
*/


int main() {
    // This stores everything
    AdjacencyList output_graph;

    // Collect input
    int no_of_lines, power_iterations;
    cin >> no_of_lines;
    cin >> power_iterations;
    string from, to;
    for (int i = 0; i < no_of_lines; i++) {
        cin >> from;
        cin >> to;
        // Inserts from, to into the graph
        output_graph.insert_edge(from, to);
    }

    // Create a graph object
    output_graph.simple_page_rank(power_iterations);

    return 0;
}
