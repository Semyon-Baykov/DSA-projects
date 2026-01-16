#include <iostream>
#include <sstream>

#include "AVLtree.h"

using namespace std;


// Checks if name is made of a-z, A-Z, or spaces, and removes ""
string create_valid_name(string n) {
	string output;
	for (std::string::size_type j = 1; j < n.size()-1; j++) {
		if (n[j] != ' ' && !isalpha(n[j])) {
			return "_";
		}
		output += n[j];
	}
	return output;
}

// Checks if id is 8 digits and numbers only
bool is_valid_id(string id) {
	if (id.size() != 8) {
		return false;
	}
	for (char c : id) {
		if (!isdigit(c)) {
			return false;
		}
	}
	return true;
}

int main() {
	// Start with avl tree instance
	AVLtree tree;

	// Take and perform commands
	string cmds;
	getline(cin, cmds);

	int cmds_num = stoi(cmds);
	for (int i = 0; i < cmds_num; i++) {
		getline(cin, cmds);
		istringstream iss(cmds);
		string cmd;
		iss >> cmd;

		if (cmd == "insert") {

			// Handle the name
			iss >> cmd;
			string name = create_valid_name(cmd);
			if (name == "_") {
				cout << "unsuccessful" << endl;
				continue;
			}

			// Handle the id
			iss >> cmd;
			if (!is_valid_id(cmd)) {
				cout << "unsuccessful" << endl;
				continue;
			}

			// Perform cmd
			tree.insert(name, cmd);
			cout << "successful" << endl;

		} else if (cmd == "remove") {

			// Verify given id
			iss >> cmd;
			if (!is_valid_id(cmd)) {
				cout << "unsuccessful" << endl;
				continue;
			}

			// Perform cmd
			tree.remove(cmd);

		} else if (cmd == "search") {

			// Take input and verify name, id, or error
			iss >> cmd;
			bool is_name;
			if (is_valid_id(cmd)) {
				is_name = false;
			} else if (create_valid_name(cmd) != "_") {
				cmd = create_valid_name(cmd);
				is_name = true;
			} else {
				cout << "unsuccessful" << endl;
				continue;
			}

			// Perform cmd
			tree.search(cmd, is_name);


		} else if (cmd == "printInorder") {

			tree.print_inorder();
			cout << endl;

		} else if (cmd == "printPreorder") {

			tree.print_preorder();
			cout << endl;

		} else if (cmd == "printPostorder") {

			tree.print_postorder();
			cout << endl;

		} else if (cmd == "printLevelCount") {

			tree.print_level_count();

		} else if (cmd == "removeInorder") {

			iss >> cmd;
			tree.remove_inorder(stoi(cmd));

		} else {

			cout << "unsuccessful" << endl;

		}
	}

	return 0;
}
