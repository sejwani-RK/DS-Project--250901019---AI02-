#include "Package.h"
#include <algorithm>
using namespace std;

class AVLTreeScheduler {
private:
    struct AVLNode {
        Package data;
        AVLNode* left;
        AVLNode* right;
        int height;

        explicit AVLNode(Package d) {
            data = d;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };

    AVLNode* root;
    int count;

    // Tie-break rule: smaller priority first, then smaller pkgID
    bool comesBefore(const Package& a, const Package& b) {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.pkgID < b.pkgID;
    }

    int getHeight(AVLNode* node) {
        if (node == nullptr)
            return 0;
        return node->height;
    }

    int getBalance(AVLNode* node) {
        if (node == nullptr)
            return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    void updateHeight(AVLNode* node) {
        if (node != nullptr) {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    AVLNode* rebalance(AVLNode* node) {
        updateHeight(node);
        int balance = getBalance(node);

        // LL
        if (balance > 1 && getBalance(node->left) >= 0)
            return rightRotate(node);

        // RR
        if (balance < -1 && getBalance(node->right) <= 0)
            return leftRotate(node);

        // LR
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RL
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    AVLNode* insertNode(AVLNode* node, const Package& data, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new AVLNode(data);
        }

        if (comesBefore(data, node->data)) {
            node->left = insertNode(node->left, data, inserted);
        } else if (comesBefore(node->data, data)) {
            node->right = insertNode(node->right, data, inserted);
        } else {
            // Exact duplicate (same priority AND same pkgID)
            inserted = false;
            return node;
        }

        return rebalance(node);
    }

    AVLNode* minNode(AVLNode* node) {
        AVLNode* curr = node;
        while (curr != nullptr && curr->left != nullptr) {
            curr = curr->left;
        }
        return curr;
    }

    AVLNode* removeNode(AVLNode* node, const Package& target, bool& removed, Package& removedData) {
        if (node == nullptr)
            return nullptr;

        if (comesBefore(target, node->data)) {
            node->left = removeNode(node->left, target, removed, removedData);
        } else if (comesBefore(node->data, target)) {
            node->right = removeNode(node->right, target, removed, removedData);
        } else {
            removed = true;
            removedData = node->data;

            if (node->left == nullptr || node->right == nullptr) {
                AVLNode* child = (node->left != nullptr) ? node->left : node->right;
                delete node;
                return child;
            }

            AVLNode* successor = minNode(node->right);
            node->data = successor->data;
            Package ignored;
            bool dummyRemoved = false;
            node->right = removeNode(node->right, successor->data, dummyRemoved, ignored);
        }

        return rebalance(node);
    }

    // Completed recursive search by pkgID
    AVLNode* findNode(AVLNode* node, int pkgID) {
        if (node == nullptr)
            return nullptr;

        if (pkgID == node->data.pkgID)
            return node;

        AVLNode* leftResult = findNode(node->left, pkgID);
        if (leftResult != nullptr)
            return leftResult;

        return findNode(node->right, pkgID);
    }

    void destroyTree(AVLNode* node) {
        if (node == nullptr)
            return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    AVLTreeScheduler() {
        root = nullptr;
        count = 0;
    }

    ~AVLTreeScheduler() {
        clear();
    }

    void insertPackage(const Package& p) {
        bool inserted = false;
        root = insertNode(root, p, inserted);
        if (inserted) {
            count++;
        }
    }

    Package* findbyID(int id) {
        AVLNode* res = findNode(root, id);
        if (res == nullptr)
            return nullptr;
        return &(res->data);
    }

    bool updatePriority(int id, int newPriority) {
        AVLNode* targetNode = findNode(root, id);
        if (targetNode == nullptr)
            return false;

        Package oldPkg = targetNode->data;
        Package removedData;
        bool removed = false;
        root = removeNode(root, oldPkg, removed, removedData);
        if (!removed)
            return false;

        oldPkg.priority = newPriority;
        bool inserted = false;
        root = insertNode(root, oldPkg, inserted);
        return inserted;
    }

    bool popNextBuild(Package& outPkg) {
        AVLNode* best = minNode(root);
        if (best == nullptr)
            return false;

        Package target = best->data;
        bool removed = false;
        Package removedData;
        root = removeNode(root, target, removed, removedData);
        if (!removed)
            return false;

        outPkg = removedData;
        outPkg.built = true;
        count--;
        return true;
    }

    void clear() {
        destroyTree(root);
        root = nullptr;
        count = 0;
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }
};
