#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include <cstddef>
#include <functional>
#include <utility>

struct Node {
    int userID; // Unique for every node
    std::string email;
    std::string username;
    std::string displayName;
    std::string status;

    Node(int userID, std::string email, std::string username, std::string displayName, std::string status){
        this->userID = userID;
        this->email = email;
        this->username = username;
        this->displayName = displayName;
        this->status = status;
    }
};

class HashMap {
private:
    std::vector<std::list<Node*>> buckets;
    int bucketNumber; 
    float loadFactor; // size / bucketNumber
    float maxLoadFactor; // Max load factor before bucketNumber increases
    int size; // Number of nodes

    std::vector<Node*> findByValue(std::string Node::*field, const std::string& value) {
        std::vector<Node*> matches;

        // Searches in every bucket's linked list.
        for (const std::list<Node*>& bucket : buckets) {
            for (Node* node : bucket) {
                if (node->*field == value) {
                    matches.push_back(node);
                }
            }
        }

        return matches;
    }

    Node* findOneByValue(std::string Node::*field, const std::string& value) {
        for (const std::list<Node*>& bucket : buckets) {
            for (Node* node : bucket) {
                if (node->*field == value) {
                    return node;
                }
            }
        }

        return nullptr;
    }

    void rehash() {
        std::vector<std::list<Node*>> newBuckets(bucketNumber * 2);

        //
        for (std::list<Node*>& bucket : buckets) {
            for (Node* node : bucket) {
                std::size_t key = std::hash<int>{}(node->userID) % newBuckets.size();
                newBuckets[key].push_back(node);
            }
        }

        buckets = std::move(newBuckets); //
        bucketNumber *= 2;
        loadFactor = static_cast<float>(size) / bucketNumber; // Updates loadFactor
    }

public:
    HashMap(int bucketCount) {
        if (bucketCount <= 0) {
            bucketCount = 1;
        }

        buckets = std::vector<std::list<Node*>>(static_cast<std::size_t>(bucketCount));
        size = 0;
        bucketNumber = bucketCount;
        loadFactor = 0.0f;
        maxLoadFactor = 1.0f;
    }

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    ~HashMap() {
        //Searches through eat bucket's linked list and delete the nodes in the list.
        for (const std::list<Node*>& bucket : buckets) {
            for (Node* node : bucket) {
                delete node;
            }
        }
    }

    std::size_t hash(int userID) {
        return std::hash<int>{}(userID) % buckets.size();
    }

    void insert(int userID, std::string email, std::string username, std::string displayName, std::string status) {
        std::size_t key = hash(userID);
        buckets[key].push_back(new Node(userID, email, username, displayName, status));
        size++;
        loadFactor = static_cast<float>(size) / bucketNumber;

        if (loadFactor > maxLoadFactor) {
            rehash();
        }
    }

    bool find(int userID) {
        std::size_t key = hash(userID);

        for (Node* node : buckets[key]) {
            if (node->userID == userID) {
                return true;
            }
        }

        return false;
    }

    std::vector<Node*> findByDisplayName(const std::string& displayName) {
        return findByValue(&Node::displayName, displayName);
    }

    Node* findByUsername(const std::string& username) {
        return findOneByValue(&Node::username, username);
    }

    std::vector<Node*> findByStatus(const std::string& status) {
        return findByValue(&Node::status, status);
    }

    Node* findByEmail(const std::string& email) {
        return findOneByValue(&Node::email, email);
    }

    bool remove(int userID) {
        std::size_t key = hash(userID);

        // This searches for the bucket by a key, and then, it travels through the linked list to find the node
        for (std::list<Node*>::iterator it = buckets[key].begin(); it != buckets[key].end(); ++it) {
            if ((*it)->userID == userID) {
                delete *it;
                buckets[key].erase(it);
                size--;
                loadFactor = static_cast<float>(size) / bucketNumber;
                return true;
            }
        }

        return false;
    }
    //Loops through each node and travels through each list
    void removeAll() {
        for (std::list<Node*>& bucket : buckets) {
            for (Node* node : bucket) {
                delete node;
            }
            bucket.clear();
        }

        size = 0;
        loadFactor = 0.0f;
    }
};

