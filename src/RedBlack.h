#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

enum Color { RED, BLACK };

struct RBNode {
    RBNode* left;
    RBNode* right;
    RBNode* parent;
    int userID;
    std::string email;
    std::string username;
    std::string displayName;
    std::string status;
    Color color;

    RBNode(int id, std::string emailValue, std::string usernameValue,
           std::string displayNameValue, std::string statusValue)
        : left(nullptr),
          right(nullptr),
          parent(nullptr),
          userID(id),
          email(std::move(emailValue)),
          username(std::move(usernameValue)),
          displayName(std::move(displayNameValue)),
          status(std::move(statusValue)),
          color(RED) {}
};

class RedBlackTree {
private:
    RBNode* root;

    void leftRotate(RBNode* x) {
        RBNode* y = x->right;
        x->right = y->left;
        if (y->left)
            y->left->parent = x;

        y->parent = x->parent;
        if (!x->parent)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rightRotate(RBNode* y) {
        RBNode* x = y->left;
        y->left = x->right;
        if (x->right)
            x->right->parent = y;

        x->parent = y->parent;
        if (!y->parent)
            root = x;
        else if (y == y->parent->right)
            y->parent->right = x;
        else
            y->parent->left = x;

        x->right = y;
        y->parent = x;
    }

    // Fixes when a red parent has a red child
    void fixInsert(RBNode* node) {
        while (node != root && node->parent->color == RED) {
            RBNode* grandparent = node->parent->parent;

            // If the node's parents is its grandparent's left child
            if (node->parent == grandparent->left) {
                RBNode* uncle = grandparent->right;
                if (uncle && uncle->color == RED) {
                    node->parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    node = grandparent;
                //If the node is black, rotate 
                } else {
                    //Rotate left if the node is it's parents right child
                    if (node == node->parent->right) {
                        node = node->parent;
                        leftRotate(node);
                    }
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    rightRotate(node->parent->parent);
                }
            // If the node's parents is its grandparent's right child
            } else {
                RBNode* uncle = grandparent->left;
                if (uncle && uncle->color == RED) {
                    node->parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    node = grandparent;
                } else {
                    //Rotate left if the node is it's parents left child
                    if (node == node->parent->left) {
                        node = node->parent;
                        rightRotate(node);
                    }
                    node->parent->color = BLACK;
                    node->parent->parent->color = RED;
                    leftRotate(node->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    // Replaces old node with new node;
    void transplant(RBNode* oldNode, RBNode* newNode) {
        if (!oldNode->parent)
            root = newNode;
        else if (oldNode == oldNode->parent->left)
            oldNode->parent->left = newNode;
        else
            oldNode->parent->right = newNode;

        if (newNode)
            newNode->parent = oldNode->parent;
    }

    // Fixes when a red parent has a red child
    void fixDelete(RBNode* node, RBNode* parent) {
        while (node != root && (!node || node->color == BLACK)) {
            if (!parent)
                break;

            if (node == parent->left) {
                RBNode* sibling = parent->right;

                if (sibling && sibling->color == RED) {
                    sibling->color = BLACK;
                    parent->color = RED;
                    leftRotate(parent);
                    sibling = parent->right;
                }

                if ((!sibling || (sibling->left == nullptr || sibling->left->color == BLACK)) &&
                    (!sibling || (sibling->right == nullptr || sibling->right->color == BLACK))) {
                    if (sibling)
                        sibling->color = RED;
                    node = parent;
                    parent = node->parent;
                } else {
                    if (!sibling || !sibling->right || sibling->right->color == BLACK) {
                        if (sibling) {
                            if (sibling->left)
                                sibling->left->color = BLACK;
                            sibling->color = RED;
                            rightRotate(sibling);
                        }
                        sibling = parent->right;
                    }
                    if (sibling) {
                        sibling->color = parent->color;
                        if (sibling->right)
                            sibling->right->color = BLACK;
                    }
                    parent->color = BLACK;
                    leftRotate(parent);
                    node = root;
                }
            } else {
                RBNode* sibling = parent->left;

                if (sibling && sibling->color == RED) {
                    sibling->color = BLACK;
                    parent->color = RED;
                    rightRotate(parent);
                    sibling = parent->left;
                }

                if ((!sibling || (sibling->left == nullptr || sibling->left->color == BLACK)) &&
                    (!sibling || (sibling->right == nullptr || sibling->right->color == BLACK))) {
                    if (sibling)
                        sibling->color = RED;
                    node = parent;
                    parent = node->parent;
                } else {
                    if (!sibling || !sibling->left || sibling->left->color == BLACK) {
                        if (sibling) {
                            if (sibling->right)
                                sibling->right->color = BLACK;
                            sibling->color = RED;
                            leftRotate(sibling);
                        }
                        sibling = parent->left;
                    }
                    if (sibling) {
                        sibling->color = parent->color;
                        if (sibling->left)
                            sibling->left->color = BLACK;
                    }
                    parent->color = BLACK;
                    rightRotate(parent);
                    node = root;
                }
            }
        }
        if (node)
            node->color = BLACK;
    }
    // Finds the smallest child starting from a specified node.
    RBNode* minimum(RBNode* node) const {
        while (node && node->left)
            node = node->left;
        return node;
    }
    
    //Finds a node with the given id in pre-order
    RBNode* findNode(RBNode* node, int userID) const {
        if (!node)
            return nullptr;
        if (userID < node->userID)
            return findNode(node->left, userID);
        if (userID > node->userID)
            return findNode(node->right, userID);
        return node;
    }

    // Recursive function that deletes all nodes pre-order
    void destroyTree(RBNode* node) {
        if (!node)
            return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    void inorder(RBNode* node) const {
        if (!node)
            return;
        inorder(node->left);
        std::cout << node->userID << ' ';
        inorder(node->right);
    }

    void findNodesByValue(RBNode* node, std::string RBNode::*field,
                          const std::string& value,
                          std::vector<RBNode*>& matches) const {
        if (!node)
            return;

        findNodesByValue(node->left, field, value, matches);
        if (node->*field == value)
            matches.push_back(node);
        findNodesByValue(node->right, field, value, matches);
    }

    RBNode* findNodeByValue(RBNode* node, std::string RBNode::*field,
                            const std::string& value) const {
        if (!node)
            return nullptr;

        RBNode* match = findNodeByValue(node->left, field, value);
        if (match)
            return match;
        if (node->*field == value)
            return node;
        return findNodeByValue(node->right, field, value);
    }

public:
    RedBlackTree() : root(nullptr) {}

    ~RedBlackTree() {
        destroyTree(root);
    }

    RedBlackTree(const RedBlackTree&) = delete;
    RedBlackTree& operator=(const RedBlackTree&) = delete;

    void insert(int userID, const std::string& email,
                const std::string& username,
                const std::string& displayName,
                const std::string& status) {
        RBNode* parent = nullptr;
        RBNode* current = root;

        while (current) {
            parent = current;
            if (userID < current->userID)
                current = current->left;
            else if (userID > current->userID)
                current = current->right;
            else
                return;
        }

        RBNode* node = new RBNode(userID, email, username, displayName, status);
        node->parent = parent;
        if (!parent)
            root = node;
        else if (userID < parent->userID)
            parent->left = node;
        else
            parent->right = node;

        fixInsert(node);
    }

    bool deleteNode(int userID) {
        RBNode* node = findNode(root, userID);
        if (!node)
            return false;

        RBNode* y = node;
        RBNode* x = nullptr;
        RBNode* xParent = nullptr;
        Color originalColor = y->color;

        if (!node->left) {
            x = node->right;
            xParent = node->parent;
            transplant(node, node->right);
        } else if (!node->right) {
            x = node->left;
            xParent = node->parent;
            transplant(node, node->left);
        } else {
            y = minimum(node->right);
            originalColor = y->color;
            x = y->right;
            xParent = y->parent;

            if (y->parent == node) {
                if (x)
                    x->parent = y;
                xParent = y;
            } else {
                transplant(y, y->right);
                y->right = node->right;
                y->right->parent = y;
            }

            transplant(node, y);
            y->left = node->left;
            y->left->parent = y;
            y->color = node->color;
        }

        delete node;
        if (originalColor == BLACK)
            fixDelete(x, xParent);
        return true;
    }

    void removeAll() {
        destroyTree(root);
        root = nullptr;
    }

    RBNode* search(int userID) const {
        return findNode(root, userID);
    }

    bool contains(int userID) const {
        return search(userID) != nullptr;
    }

    std::vector<RBNode*> findByDisplayName(const std::string& displayName) const {
        std::vector<RBNode*> matches;
        findNodesByValue(root, &RBNode::displayName, displayName, matches);
        return matches;
    }

    RBNode* findByUsername(const std::string& username) const {
        return findNodeByValue(root, &RBNode::username, username);
    }

    std::vector<RBNode*> findByStatus(const std::string& status) const {
        std::vector<RBNode*> matches;
        findNodesByValue(root, &RBNode::status, status, matches);
        return matches;
    }

    RBNode* findByEmail(const std::string& email) const {
        return findNodeByValue(root, &RBNode::email, email);
    }

    void inorder() const {
        inorder(root);
        std::cout << '\n';
    }

    RBNode* getRoot() const {
        return root;
    }

    // Checks if a node is a valid color
    bool isValid() const {
        if (!root)
            return true;
        if (root->color != BLACK)
            return false;

        struct Validation {
            bool operator()(RBNode* node, int& blackHeight) const {
                if (!node) {
                    blackHeight = 1;
                    return true;
                }
                // Checks if a red node has a red child
                if (node->color == RED &&
                    ((node->left && node->left->color == RED) ||
                     (node->right && node->right->color == RED)))
                    return false;


                // Checks if every path has the same number of black nodes
                int leftHeight = 0;
                int rightHeight = 0;
                if (!operator()(node->left, leftHeight) ||
                    !operator()(node->right, rightHeight) ||
                    leftHeight != rightHeight)
                    return false;

                blackHeight = leftHeight + (node->color == BLACK ? 1 : 0);
                return true;
            }
        };

        int blackHeight = 0;
        return Validation()(root, blackHeight);
    }
};
