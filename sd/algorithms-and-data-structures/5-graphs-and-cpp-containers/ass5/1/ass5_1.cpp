#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : value(val), left(nullptr), right(nullptr) {}
};

void addNode(unordered_map<int, TreeNode*>& nodes, int parent, int left, int right) {
    if (nodes.find(parent) == nodes.end()) {
        nodes[parent] = new TreeNode(parent);
    }
    if (left != 0) {
        if (nodes.find(left) == nodes.end()) {
            nodes[left] = new TreeNode(left);
        }
        nodes[parent]->left = nodes[left];
    }
    if (right != 0) {
        if (nodes.find(right) == nodes.end()) {
            nodes[right] = new TreeNode(right);
        }
        nodes[parent]->right = nodes[right];
    }
}

int findDepth(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    int leftDepth = findDepth(root->left);
    int rightDepth = findDepth(root->right);
    return max(leftDepth, rightDepth) + 1;
}

void deleteTree(TreeNode* root, unordered_set<TreeNode*>& deletedNodes) {
    if (root == nullptr || deletedNodes.find(root) != deletedNodes.end()) {
        return;
    }
    deleteTree(root->left, deletedNodes);
    deleteTree(root->right, deletedNodes);
    deletedNodes.insert(root);
    delete root;
    root = nullptr; // putting the root to nullptr to prevent double free()
}

int main() {
    int n;
    cin >> n;
    
    unordered_map<int, TreeNode*> nodes;
    
    for (int i = 0; i < n; i++) {
        int nr, left, right;
        cin >> nr >> left >> right;
        addNode(nodes, nr, left, right);
    }

    TreeNode* root = nodes[1];
    int depth = findDepth(root);
    
    cout << "Depth is " << depth << endl;

    // Clean up the nodes in the unordered_map
    unordered_set<TreeNode*> deletedNodes;  // to keep track of deleted nodes
    for (auto& pair : nodes) {
        deleteTree(pair.second, deletedNodes);  //  delete each node and its children
    }
    nodes.clear();  // Clear the unordered_map 

    return 0;
}
