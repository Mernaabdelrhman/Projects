#include <iostream>
#include <unordered_map>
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
        nodes[left] = new TreeNode(left);
        nodes[parent]->left = nodes[left];
    }
    if (right != 0) {
        nodes[right] = new TreeNode(right);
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
    
    cout << "depth is " << depth << endl;
    return 0;
}