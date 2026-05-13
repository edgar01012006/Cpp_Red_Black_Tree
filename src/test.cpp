#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <cmath>
#include <algorithm>
#include "RBTree.hpp"

// Helper to get height for spacing calculations
int getHeight(RBTree::Node* node, RBTree::Node* NIL) {
    if (node == NIL) return 0;
    return 1 + std::max(getHeight(node->left, NIL), getHeight(node->right, NIL));
}

void printVertical(RBTree::Node* root, RBTree::Node* NIL) {
    if (root == NIL) {
        std::cout << "Empty Tree" << std::endl;
        return;
    }

    int height = getHeight(root, NIL);
    std::queue<RBTree::Node*> q;
    q.push(root);

    int maxLevel = height;
    for (int i = 0; i < maxLevel; i++) {
        int levelNodes = std::pow(2, i);
        // Initial spacing before the first node of the level
        int firstSpace = std::pow(2, maxLevel - i) - 1;
        // Spacing between nodes in the same level
        int betweenSpace = std::pow(2, maxLevel - i + 1) - 1;

        std::cout << std::string(firstSpace * 2, ' ');

        for (int j = 0; j < levelNodes; j++) {
            RBTree::Node* curr = q.front();
            q.pop();

            if (curr != NIL) {
                std::string colorStr = (curr->color == RBTree::RED) ? "R" : "B";
                // Print key with color
                printf("%2d(%s)", curr->key, colorStr.c_str());
                q.push(curr->left);
                q.push(curr->right);
            } else {
                std::cout << "  NIL ";
                q.push(NIL);
                q.push(NIL);
            }
            std::cout << std::string(betweenSpace * 2, ' ');
        }
        std::cout << "\n\n";
    }
}

// Keep your existing property verification
bool verifyProperties(RBTree::Node* node, RBTree::Node* NIL, std::string& error) {
    if (node == NIL) return true;
    if (node->color == RBTree::RED) {
        if (node->left->color == RBTree::RED || node->right->color == RBTree::RED) {
            error = "Violation: Red node " + std::to_string(node->key) + " has a red child.";
            return false;
        }
    }
    if (node->left != NIL && node->left->parent != node) {
        error = "Violation: Left child parent mismatch at " + std::to_string(node->key);
        return false;
    }
    if (node->right != NIL && node->right->parent != node) {
        error = "Violation: Right child parent mismatch at " + std::to_string(node->key);
        return false;
    }
    return verifyProperties(node->left, NIL, error) && verifyProperties(node->right, NIL, error);
}

int main() {
    RBTree tree;
    std::vector<int> testKeys = {10, 20, 30, 15, 25, 5, 1};

    std::cout << "--- Red-Black Tree Vertical Visualization ---" << std::endl;

    for (int key : testKeys) {
        std::cout << "\nInserting: " << key << "\n" << std::endl;
        tree.insert(key);
        
        printVertical(tree.getRoot(), tree.getNil());

        std::string errorMsg = "";
        if (tree.getRoot() != tree.getNil() && tree.getRoot()->color != RBTree::BLACK) {
            std::cout << "[!] ERROR: Root is not BLACK." << std::endl;
        }
        if (!verifyProperties(tree.getRoot(), tree.getNil(), errorMsg)) {
            std::cout << "[!] " << errorMsg << std::endl;
        }
        std::cout << "--------------------------------------------" << std::endl;
    }

    return 0;
}