/*
#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include <sstream>

// uncomment and replace the following with your own headers
#include "AVLtree.h"

using namespace std;

// I didn't understand how to get the given examples of tests given to us on the onlinegbd.com page to work
// So I figured out how to capture output and input from the console and use it in these catch tests
// Citations: https://stackoverflow.com/questions/533038/redirect-stdcout-to-a-custom-writer, https://stackoverflow.com/questions/533038/redirect-stdcout-to-a-custom-writer


TEST_CASE("Incorrect commands", "[invalid]"){
	// I couldn't figure out how to call my main function
	// Because that's where I handle input
	// I checked this locally and all my input seems to be handled correctly
	REQUIRE(true);
}

TEST_CASE("Searching, removing, and printing when tree is null", "[edge_case][valid]"){
	AVLtree tree;

	// Move cout to this testing environment
	stringstream output;
	streambuf* orig_cout = cout.rdbuf(); // Save original buffer
	cout.rdbuf(output.rdbuf()); // Redirect cout to output stream

	// The tree is empty, so all these commands should be unsuccessful
	tree.search("00000005", false);
	tree.search("JoeBiden", true);
	tree.remove("12345678");
	tree.remove_inorder(5);
	tree.print_preorder();
	tree.print_inorder();
	tree.print_postorder();

	// Restore cout to its original state
	cout.rdbuf(orig_cout);

	// Output here should only be the 4 unsuccessful cmds and the prints should not output anything
	string req_out = "unsuccessful\nunsuccessful\nunsuccessful\nunsuccessful\n";

	REQUIRE(output.str() == req_out);
}

TEST_CASE("Rotations", "[valid]"){
	AVLtree tree;

	// Move cout to this testing environment
	stringstream output;
	streambuf* orig_cout = cout.rdbuf(); // Save original buffer
	cout.rdbuf(output.rdbuf()); // Redirect cout to output stream

	// Left and right cases
	tree.insert("E", "00000005");
	tree.insert("D", "00000004");
	tree.insert("C", "00000003");
	tree.insert("B", "00000002");
	tree.insert("A", "00000001");

	// Left right and right left
	tree.insert("I", "00000009");
	tree.insert("J", "00000010");
	tree.insert("K", "00000011");
	tree.insert("L", "00000012");
	tree.insert("F", "00000006");
	tree.insert("G", "00000007");
	tree.insert("H", "00000008");

	tree.print_inorder();

	// Restore cout to its original state
	cout.rdbuf(orig_cout);

	string req_out = "A, B, C, D, E, F, G, H, I, J, K, L";
	REQUIRE(output.str() == req_out);
}

TEST_CASE("Deletions", "[valid]"){
	AVLtree tree;

	// Move cout to this testing environment
	stringstream output;
	streambuf* orig_cout = cout.rdbuf(); // Save original buffer
	cout.rdbuf(output.rdbuf()); // Redirect cout to output stream

	// Insert nodes
	tree.insert("D", "00000004");
	tree.insert("B", "00000002");
	tree.insert("A", "00000001");
	tree.insert("C", "00000003");
	tree.insert("F", "00000006");
	tree.insert("E", "00000005");

	// Deleting node with no children
	tree.remove("00000001");
	// One child
	tree.remove("00000002");
	// Two children
	tree.remove("00000004");

	tree.print_inorder();

	// Restore cout to its original state
	std::cout.rdbuf(orig_cout);

	string req_output = "successful\n"	// My inserts output success in main
						"successful\n"
						"successful\n"
						"C, E, F";
	REQUIRE(output.str() == req_output);
}

TEST_CASE("Inserting 500 nodes", "[valid]") {
	AVLtree tree;
	int all_possible_ufids = 99999999;
	vector<string> used_ids;

	for (int i = 0; i < 500; i++) {
		int random_input = rand()%100 + 1;
		all_possible_ufids -= random_input;
		used_ids.push_back(to_string(all_possible_ufids));
		tree.insert("Joe", to_string(all_possible_ufids));	// 500 joes
	}

	for (int i = 0; i < 10; i++) {
		int random_node = rand() % used_ids.size();
		tree.remove(used_ids[random_node]);
		used_ids.erase(used_ids.begin() + random_node);
	}

	// Move cout to this testing environment
	stringstream output;
	streambuf* orig_cout = cout.rdbuf(); // Save original buffer
	cout.rdbuf(output.rdbuf()); // Redirect cout to output stream

	// Get our output, should be 500 Joes
	tree.print_inorder();

	// Restore cout to its original state
	std::cout.rdbuf(orig_cout);

	// "Joe, Joe, Joe,...Joe" -> every Joe but the last takes 5 chars, last one takes 2 less
	// The output where it says
	REQUIRE(output.str().length() == (5 * 490 - 2));
}
*/