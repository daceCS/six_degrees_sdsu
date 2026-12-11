#pragma once
#include "Node.h"

// An undirected, unweighted graph stored as adjacency lists.
// Vertices are numbered 0, 1, 2, ... in the order they are added.
// adj_[v] is the head of a chain of Node<int>. Each node holds one neighbor of v.
// Graph is not a template: vertices are always numbered with int.
//
// RULES (do not change):
//   - Keep every name and signature exactly as written.
//   - New neighbors go at the FRONT of a chain.
class Graph {
private:
    Node<int>** adj_;     // an array of capacity_ chain heads
    int capacity_;        // the most vertices this graph can hold
    int numVertices_;     // how many vertices have been added
    int numEdges_;        // how many friendships (each counted once)

public:
    Graph(int capacity) : adj_(nullptr), capacity_(capacity), numVertices_(0), numEdges_(0) {
        adj_ = new Node<int>*[capacity_];
        for (int v = 0; v < capacity_; v++) {
            adj_[v] = nullptr;
        }
    }

    ~Graph() {
        for (int v = 0; v < capacity_; v++) {
            Node<int>* current = adj_[v];
            while (current != nullptr) {
                Node<int>* doomed = current;
                current = current->next;
                delete doomed->data;
                delete doomed;
            }
        }
        delete[] adj_;
    }

    // Adds a vertex and returns its number. Returns -1 if the graph is full. GIVEN.
    int addVertex() {
        if (numVertices_ == capacity_) {
            return -1;
        }
        numVertices_++;
        return numVertices_ - 1;
    }

    bool hasEdge(int a, int b) const {
        if (a < 0 || a >= numVertices_) {
            return false;
        }
        for (Node<int>* current = adj_[a]; current != nullptr; current = current->next) {
            if (*current->data == b) {
                return true;
            }
        }
        return false;
    }
    bool addEdge(int a, int b) {
        if (a < 0 || a >= numVertices_ || b < 0 || b >= numVertices_) {
            return false;
        }
        if (a == b || hasEdge(a, b)) {
            return false;
        }
        Node<int>* nodeForA = new Node<int>(new int(b));
        nodeForA->next = adj_[a];
        adj_[a] = nodeForA;

        Node<int>* nodeForB = new Node<int>(new int(a));
        nodeForB->next = adj_[b];
        adj_[b] = nodeForB;

        numEdges_++;
        return true;
    }

    int degree(int v) const {
        if (v < 0 || v >= numVertices_) {
            return 0;
        }
        int count = 0;
        for (Node<int>* current = adj_[v]; current != nullptr; current = current->next) {
            count++;
        }
        return count;
    }

    // The first node in v's chain. Walk it with ->next. GIVEN.
    Node<int>* neighbors(int v) const {
        return adj_[v];
    }

    int numVertices() const { return numVertices_; }
    int numEdges() const { return numEdges_; }
};
