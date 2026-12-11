#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================


// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];
    for (int v = 0; v < MAX_PEOPLE; v++) {
        people_[v] = nullptr;
    }
}

// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int v = 0; v < MAX_PEOPLE; v++) {
        delete people_[v];
    }
    delete[] people_;
}

bool Network::load(const std::string& fileName) {
    std::ifstream in(fileName);
    if (!in.is_open()) {
        std::cout << "Error: could not open file " << fileName << std::endl;
        return false;
    }

    std::string line;
    while (nextLine(in, line)) {
        std::string keyword;
        std::string rest;
        splitFirst(line, keyword, rest);

        if (keyword == "PERSON") {
            std::string name;
            std::string bio;
            splitFirst(rest, name, bio);
            if (index_.count(name) > 0) {
                std::cout << "Error: " << name << " is listed twice." << std::endl;
                return false;
            }
            int v = graph_.addVertex();
            if (v == -1) {
                std::cout << "Error: the network is full." << std::endl;
                return false;
            }
            people_[v] = new Person(name, bio);
            index_[name] = v;
        } else if (keyword == "FRIENDS") {
            std::string first;
            std::string second;
            splitFirst(rest, first, second);
            int a = indexOf(first);
            if (a == -1) {
                std::cout << "Error: " << first << " is not in the network." << std::endl;
                return false;
            }
            int b = indexOf(second);
            if (b == -1) {
                std::cout << "Error: " << second << " is not in the network." << std::endl;
                return false;
            }
            if (!graph_.addEdge(a, b)) {
                std::cout << "Error: bad friendship " << first << " " << second << "." << std::endl;
                return false;
            }
        } else {
            std::cout << "Error: unknown line: " << line << std::endl;
            return false;
        }
    }
    return true;
}

// ===================== SEARCHING =====================


void Network::bfs(int start, int* parent, int* dist) const {
    int n = graph_.numVertices();
    for (int v = 0; v < n; v++) {
        parent[v] = -1;
        dist[v] = -1;
    }

    Queue<int> queue;
    dist[start] = 0;
    queue.enqueue(new int(start));

    while (!queue.isEmpty()) {
        int* front = queue.dequeue();
        int u = *front;
        delete front;

        for (Node<int>* link = graph_.neighbors(u); link != nullptr; link = link->next) {
            int w = *link->data;
            if (dist[w] == -1) {
                dist[w] = dist[u] + 1;
                parent[w] = u;
                queue.enqueue(new int(w));
            }
        }
    }
}


void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    int from = indexOf(a);
    if (from == -1) {
        std::cout << "Error: " << a << " is not in the network." << std::endl;
        return;
    }
    int to = indexOf(b);
    if (to == -1) {
        std::cout << "Error: " << b << " is not in the network." << std::endl;
        return;
    }
    if (from == to) {
        std::cout << "That is the same person." << std::endl;
        return;
    }

    int n = graph_.numVertices();
    int* parent = new int[n];
    int* dist = new int[n];
    bfs(from, parent, dist);

    if (dist[to] == -1) {
        std::cout << a << " and " << b << " are not connected." << std::endl;
    } else {
        int steps = dist[to];
        // parent[] walks backward from b to a, so fill the path from the end.
        int* path = new int[steps + 1];
        int v = to;
        for (int i = steps; i >= 0; i--) {
            path[i] = v;
            v = parent[v];
        }
        std::cout << "Degrees of separation: " << steps << std::endl;
        std::cout << "Path: ";
        for (int i = 0; i <= steps; i++) {
            if (i > 0) {
                std::cout << " -> ";
            }
            std::cout << people_[path[i]]->getName();
        }
        std::cout << std::endl;
        delete[] path;
    }

    delete[] parent;
    delete[] dist;
}


void Network::suggestFriends(const std::string& name) const {
    int v = indexOf(name);
    if (v == -1) {
        std::cout << "Error: " << name << " is not in the network." << std::endl;
        return;
    }

    int n = graph_.numVertices();
    int* mutual = new int[n];
    for (int w = 0; w < n; w++) {
        mutual[w] = 0;
    }

    // Each friend of v "votes" for every one of their own friends.
    // A person who gets k votes shares k friends with v.
    for (Node<int>* f = graph_.neighbors(v); f != nullptr; f = f->next) {
        for (Node<int>* g = graph_.neighbors(*f->data); g != nullptr; g = g->next) {
            int w = *g->data;
            if (w != v && !graph_.hasEdge(v, w)) {
                mutual[w]++;
            }
        }
    }

    std::cout << "Friend suggestions for " << name << ":" << std::endl;
    bool any = false;
    for (int w = 0; w < n; w++) {
        if (mutual[w] > 0) {
            std::cout << "  " << people_[w]->getName() << " (" << mutual[w] << " mutual)" << std::endl;
            any = true;
        }
    }
    if (!any) {
        std::cout << "  (none)" << std::endl;
    }

    delete[] mutual;
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber;
    for (Node<int>* link = graph_.neighbors(v); link != nullptr; link = link->next) {
        int w = *link->data;
        if (group[w] == 0) {
            markGroup(w, group, groupNumber);
        }
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int n = graph_.numVertices();
    int* group = new int[n];
    for (int v = 0; v < n; v++) {
        group[v] = 0;
    }

    int count = 0;
    for (int v = 0; v < n; v++) {
        if (group[v] == 0) {
            count++;
            markGroup(v, group, count);
        }
    }

    std::cout << "Friend groups: " << count << std::endl;
    for (int g = 1; g <= count; g++) {
        int size = 0;
        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                size++;
            }
        }
        std::cout << "Group " << g << " (" << size << "): ";
        bool first = true;
        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                if (!first) {
                    std::cout << ", ";
                }
                std::cout << people_[v]->getName();
                first = false;
            }
        }
        std::cout << std::endl;
    }

    delete[] group;
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    int n = graph_.numVertices();
    std::cout << "Names: " << index_.size() << std::endl;
    std::cout << "Buckets: " << index_.bucket_count() << std::endl;
    std::cout << "Load factor: " << index_.load_factor() << std::endl;

    int longest = 0;
    for (std::size_t b = 0; b < index_.bucket_count(); b++) {
        int size = (int)index_.bucket_size(b);
        if (size == 0) {
            continue;
        }
        if (size > longest) {
            longest = size;
        }
        std::cout << "Bucket " << b << ": ";
        for (int i = 0; i < size; i++) {
            std::cout << "#";
        }
        // Walk the people in vertex order so the names come out in vertex order.
        for (int v = 0; v < n; v++) {
            std::string name = people_[v]->getName();
            if (index_.bucket(name) == b) {
                std::cout << " " << name;
            }
        }
        std::cout << std::endl;
    }
    std::cout << "Longest chain: " << longest << std::endl;
}
