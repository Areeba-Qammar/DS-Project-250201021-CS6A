#ifndef AVL_LRU_H
#define AVL_LRU_H

#include <iostream>
using namespace std;

// AVL Tree node keyed by pageId, augmented with minTimestamp for O(log C) LRU eviction
struct AVLNode {
    int pageId;
    long long lastUsed;
    long long minTimestamp; // Smallest lastUsed in this node's subtree
    bool isDirty;
    int height;
    AVLNode* left;
    AVLNode* right;
};

class AVLLRU {
private:
    AVLNode* root;
    int capacity;
    int size;
    long long timer;

    long long hits;
    long long misses;
    long long evictions;
    long long writeBacks;

    // Helper: safe height getter
    int getHeight(AVLNode* node) {
        if (node == NULL) return 0;
        return node->height;
    }

    // Helper: balance factor = left height - right height
    int getBalance(AVLNode* node) {
        if (node == NULL) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    // Helper: recalculate both height and minTimestamp from children
    void updateNode(AVLNode* node) {
        if (node == NULL) return;

        int leftH = getHeight(node->left);
        int rightH = getHeight(node->right);
        node->height = 1 + (leftH > rightH ? leftH : rightH);

        long long smallest = node->lastUsed;
        if (node->left != NULL && node->left->minTimestamp < smallest) {
            smallest = node->left->minTimestamp;
        }
        if (node->right != NULL && node->right->minTimestamp < smallest) {
            smallest = node->right->minTimestamp;
        }
        node->minTimestamp = smallest;
    }

    // Right Rotation (fixes Left-Left imbalance)
    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update child first, then new parent
        updateNode(y);
        updateNode(x);
        return x;
    }

    // Left Rotation (fixes Right-Right imbalance)
    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        // Perform rotation
        y->left = x;
        x->right = T2;

        // Update child first, then new parent
        updateNode(x);
        updateNode(y);
        return y;
    }

    // Rebalance node if |balance factor| > 1
    AVLNode* rebalance(AVLNode* node) {
        updateNode(node);
        int balance = getBalance(node);

        // Left-Left Case
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rotateRight(node);
        }
        // Left-Right Case
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // Right-Right Case
        if (balance < -1 && getBalance(node->right) <= 0) {
            return rotateLeft(node);
        }
        // Right-Left Case
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // Search for pageId; if found, update lastUsed/isDirty and refresh minTimestamp on the way back up
    bool searchAndUpdate(AVLNode* node, int pageId, char op) {
        if (node == NULL) return false;

        bool found = false;
        if (pageId == node->pageId) {
            node->lastUsed = timer;
            if (op == 'W') {
                node->isDirty = true;
            }
            updateNode(node);
            return true;
        } else if (pageId < node->pageId) {
            found = searchAndUpdate(node->left, pageId, op);
        } else {
            found = searchAndUpdate(node->right, pageId, op);
        }

        if (found) {
            updateNode(node); // Refresh ancestor's minTimestamp
        }
        return found;
    }

    // Walk down the tree in O(log C) to find the node with the smallest timestamp
    AVLNode* findLRUNode(AVLNode* node) {
        while (node != NULL) {
            if (node->lastUsed == node->minTimestamp) {
                return node;
            }
            if (node->left != NULL && node->left->minTimestamp == node->minTimestamp) {
                node = node->left;
            } else {
                node = node->right;
            }
        }
        return NULL;
    }

    // Insert a new page node and rebalance
    AVLNode* insertNode(AVLNode* node, int pageId, long long ts, bool dirty) {
        if (node == NULL) {
            AVLNode* newNode = new AVLNode;
            newNode->pageId = pageId;
            newNode->lastUsed = ts;
            newNode->minTimestamp = ts;
            newNode->isDirty = dirty;
            newNode->height = 1;
            newNode->left = NULL;
            newNode->right = NULL;
            return newNode;
        }

        if (pageId < node->pageId) {
            node->left = insertNode(node->left, pageId, ts, dirty);
        } else if (pageId > node->pageId) {
            node->right = insertNode(node->right, pageId, ts, dirty);
        }

        return rebalance(node);
    }

    // Find inorder successor (leftmost node in a subtree)
    AVLNode* getMinKeyNode(AVLNode* node) {
        AVLNode* current = node;
        while (current->left != NULL) {
            current = current->left;
        }
        return current;
    }

    // Remove a node by pageId and rebalance
    AVLNode* removeNode(AVLNode* node, int pageId) {
        if (node == NULL) return NULL;

        if (pageId < node->pageId) {
            node->left = removeNode(node->left, pageId);
        } else if (pageId > node->pageId) {
            node->right = removeNode(node->right, pageId);
        } else {
            // Node to delete found
            if (node->left == NULL || node->right == NULL) {
                AVLNode* child = (node->left != NULL) ? node->left : node->right;
                delete node;
                return child;
            } else {
                // Two children: replace with inorder successor
                AVLNode* successor = getMinKeyNode(node->right);
                node->pageId = successor->pageId;
                node->lastUsed = successor->lastUsed;
                node->isDirty = successor->isDirty;
                node->right = removeNode(node->right, successor->pageId);
            }
        }

        return rebalance(node);
    }

    // In-order display helper (prints pages sorted by pageId)
    void inorderDisplay(AVLNode* node) {
        if (node == NULL) return;
        inorderDisplay(node->left);
        cout << "[P" << node->pageId << " t=" << node->lastUsed;
        if (node->isDirty) {
            cout << " dirty";
        }
        cout << "] ";
        inorderDisplay(node->right);
    }

    // Post-order cleanup helper for destructor
    void destroyTree(AVLNode* node) {
        if (node == NULL) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    // Constructor
    AVLLRU(int cap) {
        if (cap < 1) cap = 1;
        capacity = cap;
        root = NULL;
        size = 0;
        timer = 0;
        hits = 0;
        misses = 0;
        evictions = 0;
        writeBacks = 0;
    }

    // Destructor: free all nodes
    ~AVLLRU() {
        destroyTree(root);
    }

    // Access a page (returns true on HIT, false on MISS)
    bool accessPage(int pageId, char op, int& evictedPage) {
        timer++;
        evictedPage = -1;

        // Step 1: Search in O(log C) and update timestamp if found
        if (searchAndUpdate(root, pageId, op)) {
            hits++;
            return true; // Cache HIT
        }

        // Step 2: Page not found -> Cache MISS (Page Fault)
        misses++;

        // Step 3: If cache is full, find and evict the LRU page in O(log C)
        if (size == capacity) {
            AVLNode* victim = findLRUNode(root);
            evictedPage = victim->pageId;
            evictions++;
            if (victim->isDirty) {
                writeBacks++;
            }
            root = removeNode(root, evictedPage);
            size--;
        }

        // Step 4: Insert the new page in O(log C)
        root = insertNode(root, pageId, timer, (op == 'W'));
        size++;
        return false;
    }

    // Display cache sorted by pageId (in-order traversal)
    void display() {
        if (root == NULL) {
            cout << "Cache is empty.\n";
            return;
        }
        cout << "AVL Cache (" << size << "/" << capacity << ") root=P" << root->pageId
             << " height=" << root->height << " [Sorted by PageID]: ";
        inorderDisplay(root);
        cout << "\n";
    }

    // Getters (identical interface to ArrayLRU and DLLLRU)
    long long getHits() { return hits; }
    long long getMisses() { return misses; }
    long long getEvictions() { return evictions; }
    long long getWriteBacks() { return writeBacks; }
    int getSize() { return size; }

    size_t getMemoryBytes() {
        return sizeof(AVLLRU) + (sizeof(AVLNode) * size);
    }
};

#endif