#ifndef AVLTREE_H
#define AVLTREE_H
#include <string>
#endif //AVLTREE_H
using namespace std;

struct Node {
    string name;
    string ufid;
    Node* left;
    Node* right;
    int height;

    Node(string n, string u);
};

class AVLtree {
private:
    Node* root;
    int inorder_i = 0;

    int update_heigth(Node* node);
    int get_balance(Node* node);

    Node* rotate_left(Node* node);
    Node* rotate_right(Node* node);
    Node* rotate_left_right(Node* node);
    Node* rotate_right_left(Node* node);

    Node* insert_helper(Node* node, string name, string ufid);

    Node* remove_helper(Node* node, string ufid, bool& flag);

    Node* get_node(Node* node, string ufid);
    Node* get_node_inorder(Node* node, int n);
    void search_name(Node* node, string name, bool& flag);

    void print_inorder_helper(Node* node, bool& flag);
    void print_preorder_helper(Node* node, bool& flag);
    void print_postorder_helper(Node* node, bool& flag);

    void destroy_AVLtree_helper(Node* node);

public:
    void insert(string name, string ufid);

    void remove(string ufid);
    void remove_inorder(int n);

    void search(string str, bool is_name);

    void print_inorder();
    void print_preorder();
    void print_postorder();
    void print_level_count();

    AVLtree();
    ~AVLtree();
};