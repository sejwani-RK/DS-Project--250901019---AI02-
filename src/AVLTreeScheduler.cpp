#include"Package.h"
#include<algorithm>
using namespace std;

struct Node{
    Package data;
    Node* left;
    Node* right;
    int height;

    explicit Node(Package d) {
        data = d;
        left = nullptr;
        right = nullptr;
        height = 1; // New node is initially added at leaf
    }
};

class AVLTreeScheduler {
    private:
    Node* root;
    int count;

    public:
    AVLTreeScheduler() {
        root = nullptr;
        count = 0;
    };
 
    public: 

    // get hieght
    int getHeight(Node* node) {
        if (node == nullptr)
            return 0;
        return node->height;
    };

    // Get balance factor
    int getBalance(Node* node) {
        if (node == nullptr)
            return 0;
        return getHeight(node->left) - getHeight(node->right);
    };

    // Update height
    void updateHeight(Node* node) {
        if (node != nullptr) {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    };

    // Right rotation
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update heights
        updateHeight(y);
        updateHeight(x);

        // Return new root
        return x;
    };

    // Left rotation
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        // Perform rotation
        y->left = x;
        x->right = T2;

        // Update heights
        updateHeight(x);
        updateHeight(y);

        // Return new root
        return y;
    };


};