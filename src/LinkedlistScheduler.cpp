#include "Package.h"
#include<iostream>
using namespace std;

struct Node {
    Package data;
    Node* next;

    explicit Node(Package d) {
        data = d;
        next = nullptr;
    }
};

class LinkedlistScheduler {
private:
    Node* head;
    int count;

    static bool isBetterCandidate(const Package& candidate, const Package& currentBest) {
        if (candidate.priority != currentBest.priority) {
            return candidate.priority < currentBest.priority;
        }
        return candidate.pkgID < currentBest.pkgID;
    }

public:
    LinkedlistScheduler() {
        head = nullptr;
        count = 0;
    }

    LinkedlistScheduler(const LinkedlistScheduler&) = delete;
    LinkedlistScheduler& operator=(const LinkedlistScheduler&) = delete;

    // Insert package at beginning — O(1)
    void insertPackage(Package p) {
        Node* newNode = new Node(p);
        newNode->next = head;
        head = newNode;
        count++;
    }

    // Find package using ID — O(N)
    Package* findbyID(int id) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data.pkgID == id) {
                return &(current->data);
            }
            current = current->next;
        }
        return nullptr;
    }

    // Update package priority using ID — O(N)
    bool updatePriority(int id, int newPriority) {
        Package* pkg = findbyID(id);
        if (pkg != nullptr) {
            pkg->priority = newPriority;
            return true;
        }
        return false;
    }

    // Find and remove next ready package (min priority, tie-break by pkgID) — O(N)
    bool popNextBuild(Package& pkg) {
        Node* current = head;
        Node* prev = nullptr;

        Node* best = nullptr;
        Node* bestPrev = nullptr;

        while (current != nullptr) {
            if (current->data.isReady()) {
                if (best == nullptr || isBetterCandidate(current->data, best->data)) {
                    best = current;
                    bestPrev = prev;
                }
            }
            prev = current;
            current = current->next;
        }

        if (best == nullptr) {
            return false; // No ready package found
        }

        if (bestPrev == nullptr) {
            head = best->next; // Best is head
        } else {
            bestPrev->next = best->next; // Bypass best
        }

        pkg = best->data;
        pkg.built = true; // Mark as built

        delete best; // Free memory
        count--;
        return true;
    }

    // Delete all nodes iteratively
    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        count = 0;
    }

    ~LinkedlistScheduler() {
        clear();
    }

    int size() const {
        return count;
    }

    bool isEmpty() const {
        return count == 0;
    }
};
 