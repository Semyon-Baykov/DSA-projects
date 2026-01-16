#include "AVLtree.h"
#include <iostream>


/////////////////
// Node struct //
/////////////////

Node::Node(string n, string u) {
    this->name = n;
    this->ufid = u;
    this->left = nullptr;
    this->right = nullptr;
    this->height = 0;
}



///////////////////////////
// AVLtree cmd functions //
///////////////////////////

void AVLtree::insert(string name, string ufid) {
    this->root = insert_helper(this->root, name, ufid);
}

void AVLtree::remove(string ufid) {
	bool flag = false;
	this->root = remove_helper(this->root, ufid, flag);
	if (flag) {
		cout << "successful" << endl;
	} else {
		cout << "unsuccessful" << endl;
	}
}
void AVLtree::remove_inorder(int n) {
	Node* nth_node = get_node_inorder(this->root, n);

	if (nth_node == nullptr) {
		cout << "unsuccessful" << endl;
	} else {
		remove(nth_node->ufid);
	}
}


void AVLtree::search(string str, bool is_name) {
	bool flag = false;

	if (is_name) {
		search_name(this->root, str, flag);
	} else {
		Node* output = get_node(this->root, str);
		if (output != nullptr) {
			cout << output->name << endl;
			flag = true;
		}
	}

	if (!flag) cout << "unsuccessful" << endl;
}

void AVLtree::print_inorder() {
    bool flag = false;
    print_inorder_helper(this->root, flag);
}
void AVLtree::print_preorder() {
    bool flag = false;
    print_preorder_helper(this->root, flag);
}
void AVLtree::print_postorder() {
    bool flag = false;
    print_postorder_helper(this->root, flag);
}
void AVLtree::print_level_count() {
    if (this->root == nullptr) {
        cout << 0 << endl;
    } else {
	    cout << this->root->height << endl;
    }
}



///////////////////////////////////////////
// AVLtree helpers and private functions //
///////////////////////////////////////////

// Main functionality of AVL insert
Node* AVLtree::insert_helper(Node* node, string name, string ufid) {
    // Create new node if node is empty
    if (node == nullptr) {	// TODO: MAY NOT WORK
    	node = new Node(name, ufid);
    	if (this->root == nullptr) {
    		this->root = node;
    	}
    }
    // Bigger values go on the right, smaller on the left, error if equal
    else if (ufid > node->ufid) {
        node->right = insert_helper(node->right, name, ufid);
    } else if (ufid < node->ufid) {
        node->left = insert_helper(node->left, name, ufid);
    } else {
        return node;    // Terminates recursion, at least I REALLY hope so
    }

	// Update the height, 0 if no branches
	// Height is also updated in rotations bc multiple nodes can move up or down weirdly idk
	node->height = update_heigth(node);

    // Balance: perform rotations
    // Parent balancing: ll&lr >1   rl&rr <-1
    // Child balancing: ll&rl =+1   rr&lr =-1
    // Check 4 cases when we can do rotation without seg fault
    // Then in each case check 3 child rotation cases, this avoids seg faults DURING rotations
	// This is basically the same code over and over just checking different conditions

	//First two parents cases: both children are full, balance falls on one of them
	if (node->left != nullptr && node->right != nullptr) {
		if (node->left->height - node->right->height > 1) {
			// Children cases are basically the same as parent cases
			if(node->left->left != nullptr && node->left->right != nullptr) {
				if (node->left->left->height > node->left->right->height) {
					node = rotate_right(node);
				} else {
					node->left = rotate_left(node->left);
					node = rotate_right(node);
				}
			} else if (node->left->left != nullptr && node->left->right == nullptr) {
				node = rotate_right(node);
			} else {
				node->left = rotate_left(node->left);
				node = rotate_right(node);
			}
		} else if (node->right->height - node->left->height > 1) {
			// Children cases
			if (node->right->right != nullptr && node->right->left != nullptr) {
				if (node->right->right->height > node->right->left->height) {
					node = rotate_left(node);
				} else {
					node->right = rotate_right(node->right);
					node = rotate_left(node);
				}
			} else if (node->right->right != nullptr && node->right->left == nullptr) {
				node = rotate_left(node);
			} else {
				node->right = rotate_right(node->right);
				node = rotate_left(node);
			}
		}
	}
	// 3rd parent case: left child is null, right isn't
	else if (node->left != nullptr && node->right == nullptr && node->left->height > 1) {
		if (node->left->left != nullptr && node->left->right != nullptr) {
			if (node->left->left->height > node->left->right->height) {
				node = rotate_right(node);
			} else {
				node->left = rotate_left(node->left);
				node = rotate_right(node);
			}
		} else if (node->left->left != nullptr && node->left->right == nullptr) {
			node = rotate_right(node);
		} else {
			node->left = rotate_left(node->left);
			node = rotate_right(node);
		}
	}
	// 4th parent case: right is null, left isn't
	else if (node->right != nullptr && node->left == nullptr && node->right->height > 1) {
		if (node->right->right != nullptr && node->right->left != nullptr) {
			if (node->right->right->height > node->right->left->height) {
				node = rotate_left(node);
			} else {
				node->right = rotate_right(node->right);
				node = rotate_left(node);
			}
		} else if (node->right->right != nullptr && node->right->left == nullptr)
			node = rotate_left(node);
		else {
			node->right = rotate_right(node->right);
			node = rotate_left(node);
		}
	}

    // Balance: end of recursion, should be new root (or rotated node being passed on further)
    return node;
}

// Balancing helper
int AVLtree::update_heigth(Node* node) {
	int left_node_height;
	if (node->left != nullptr) {
		left_node_height = node->left->height;
	} else {
		left_node_height = 0;
	}
	int right_node_height;
	if (node->right != nullptr) {
		right_node_height = node->right->height;
	} else {
		right_node_height = 0;
	}
	return 1 + max(left_node_height, right_node_height);
}

// Rotations
// Citation: Balanced AVL trees practice problems on Stepik (modified from given example)
// https://mediasite.video.ufl.edu/Mediasite/Play/68d33125405c487abd083880c7fa0e1d1d
Node* AVLtree::rotate_left(Node* node) {
    Node* child_right = node->right;
	Node* child_right_left = node->right->left;
	child_right->left = node;
    node->right = child_right_left;

	// Push root through to stop seg fault
	if (node == this->root) {
		root = child_right;
	}
	// Update heights in case more rotation happens (LR/RL)
	node->height = update_heigth(node);
	// Same for the new child_right
	child_right->height = update_heigth(child_right);
	// And for rotated child_right_left
	if (child_right_left != nullptr) {
		child_right_left->height = update_heigth(child_right_left);
	}
    return child_right;
}
Node* AVLtree::rotate_right(Node* node) {
    Node* child_left = node->left;
	Node* child_left_right = node->left->right;
    child_left->right = node;
	node->left = child_left_right;

	// Push root through to stop seg fault
	if (node == this->root) {
		root = child_left;
	}
	// Update heights in case more rotation happens
	node->height = update_heigth(node);
	// Same for the new child_left
	child_left->height = update_heigth(child_left);
	// And for rotated child_left_right
	if (child_left_right != nullptr) {
		child_left_right->height = update_heigth(child_left_right);
	}
    return child_left;
}
/* Node* AVLtree::rotate_left_right(Node *node) {
    node->left = rotate_left(node->left);
    return rotate_right(node);
}
Node* AVLtree::rotate_right_left(Node *node) {
    node->right = rotate_right(node->right);
    return rotate_left(node);
} */

// Main functionality of AVL remove
Node* AVLtree::remove_helper(Node *node, string ufid, bool& flag) {
	if (node == nullptr) {
		return nullptr;
	}

	// Find the node first, can't use get_node because we also needs node around it
	if (ufid > node->ufid) {
		node->right = remove_helper(node->right, ufid, flag);
	} else if (ufid < node->ufid) {
		node->left = remove_helper(node->left, ufid, flag);
	} else {
		// If we're here it means target node is current node
		flag = true;

		// No children means we can just yeet it
		if (node->left == nullptr && node->right == nullptr) {
			delete node;
			return nullptr;
		}
		// Only one child means that it'll go in place of node
		if (node->left == nullptr) {
			Node* temp = node->right;
			delete node;
			return temp;
		}
		if (node->right == nullptr) {
			Node* temp = node->left;
			delete node;
			return temp;
		}
		// Both children means we have to make sure left is small and right is big
		Node* temp = node->right;
		while (temp->left != nullptr) {
			temp = temp->left;
		}
		node->name = temp->name;
		node->ufid = temp->ufid;
		node->right = remove_helper(node->right, temp->ufid, flag); // Do same for right child
	}

	return node;
}

// Traversals: inorder
void AVLtree::print_inorder_helper(Node* node, bool& flag) {
    // No need to traverse if node is empty
    if (node == nullptr) {
        return;
    }

    // Move left
    print_inorder_helper(node->left, flag);

    // Print our node, flag indicates if comma is needed
    if (flag) cout << ", ";
    cout << node->name;

    // Move on to the right, comma is needed everywhere but element one
    flag = true;
    print_inorder_helper(node->right, flag);
}
// Traversals: preorder
void AVLtree::print_preorder_helper(Node *node, bool &flag) {
    // No need to traverse if node is empty
    if (node == nullptr) {
        return;
    }

    // Print our node, flag indicates if comma is needed
    if (flag) cout << ", ";
    cout << node->name;
    flag = true;

    // Move through the entire left, then the entire right
    print_preorder_helper(node->left, flag);
    print_preorder_helper(node->right, flag);
}
// Traversals: postorder
void AVLtree::print_postorder_helper(Node* node, bool& flag) {
    // No need to traverse if node is empty
    if (node == nullptr) {
        return;
    }

    // Move through the entire left, then the entire right
    print_postorder_helper(node->left, flag);
    print_postorder_helper(node->right, flag);

    // Print our node, flag indicates if comma is needed
    if (flag) cout << ", ";
    cout << node->name;
    flag = true;
}

// Traversals: search
Node* AVLtree::get_node(Node* node, string ufid) {
	// Null nodes will be thrown out
	if (node == nullptr || node->ufid == ufid) {
		return node;
	}

	// We can speed up search by knowing which branch that our value could be
	if (ufid > node->ufid) {
		return get_node(node->right, ufid);
	} else {
		return get_node(node->left, ufid);
	}
}
Node* AVLtree::get_node_inorder(Node *node, int n) {
	if (node == nullptr) {
		return nullptr;
	}

	// Traverse the entire left
	Node* left_branch = get_node_inorder(node->left, n);
	if (left_branch != nullptr) { // I hope this works but it's supposed to
		return left_branch;		  // remove the chance for multiple rotations
	}							  // even if node was already found. Recursion is hard :(

	// Check node
	if (n == this->inorder_i) {
		return node;
	}
	this->inorder_i++;

	// Go right
	return get_node_inorder(node->right, n);
}
void AVLtree::search_name(Node* node, string name, bool& flag) {
	if (node == nullptr) {
		return;
	}

	// Search through using post order
	if (node->name == name) {
		cout << node->ufid << endl;
		flag = true;
	}
	search_name(node->left, name, flag);
	search_name(node->right, name, flag);
}



//////////////////////
// Garbage disposal //
//////////////////////

AVLtree::AVLtree() {
	this->root = nullptr;
}
AVLtree::~AVLtree() {
    destroy_AVLtree_helper(this->root);
}
void AVLtree::destroy_AVLtree_helper(Node *node) {
    if (node != nullptr) {
        destroy_AVLtree_helper(node->left);
        destroy_AVLtree_helper(node->right);
        delete node;
    }
}