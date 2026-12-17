#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const string STUDENT_NAME = "Ahmer Ebad Jahangiri";
const string ROLL_NUMBER = "F24-0917";
const int RR = 17;
const int TABLE_SIZE = 11 + (RR % 5);
const int VERTICES = 7;
const int INF = 1000000000;
const int MAX_HEAP = 100;

void showBanner() {
    time_t now = time(0);
    tm *local = localtime(&now);
    cout << "\n============================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                       ASSIGNMENT 4\n";
    cout << "============================================================\n";
    cout << "Student Name : " << STUDENT_NAME << '\n';
    cout << "Roll Number  : " << ROLL_NUMBER << '\n';
    cout << "Date         : " << put_time(local, "%d-%m-%Y") << '\n';
    cout << "Time         : " << put_time(local, "%H:%M:%S") << '\n';
    cout << "Project      : Information and Navigation System\n";
    cout << "============================================================\n";
}

int hashIndex(const string &key) {
    int sum = 0;
    for (int i = 0; i < (int)key.length(); ++i) {
        sum += (unsigned char)key[i];
    }
    return (sum + RR) % TABLE_SIZE;
}

struct ChainNode {
    string key;
    ChainNode *next;
    ChainNode(const string &value) : key(value), next(NULL) {}
};

class ChainingHashTable {
private:
    ChainNode *table[TABLE_SIZE];
    int stored;

public:
    ChainingHashTable() : stored(0) {
        for (int i = 0; i < TABLE_SIZE; ++i) table[i] = NULL;
    }

    ~ChainingHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            ChainNode *current = table[i];
            while (current) {
                ChainNode *next = current->next;
                delete current;
                current = next;
            }
        }
    }

    void insert(const string &key) {
        int index = hashIndex(key);
        ChainNode *current = table[index];
        while (current) {
            if (current->key == key) {
                cout << "Duplicate key ignored: " << key << '\n';
                return;
            }
            current = current->next;
        }
        ChainNode *node = new ChainNode(key);
        node->next = table[index];
        table[index] = node;
        ++stored;
        cout << "Inserted \"" << key << "\" at index " << index << '\n';
    }

    bool search(const string &key) const {
        int index = hashIndex(key);
        ChainNode *current = table[index];
        while (current) {
            if (current->key == key) return true;
            current = current->next;
        }
        return false;
    }

    bool remove(const string &key) {
        int index = hashIndex(key);
        ChainNode *current = table[index];
        ChainNode *previous = NULL;
        while (current) {
            if (current->key == key) {
                if (previous) previous->next = current->next;
                else table[index] = current->next;
                delete current;
                --stored;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    void display() const {
        cout << "\nSEPARATE CHAINING TABLE\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << i << ": ";
            ChainNode *current = table[i];
            if (!current) cout << "NULL";
            while (current) {
                cout << current->key << " -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
        cout << "Load factor: " << stored << "/" << TABLE_SIZE
             << " = " << (double)stored / TABLE_SIZE << '\n';
    }

    int size() const { return stored; }
};

class LinearProbingHashTable {
private:
    string table[TABLE_SIZE];
    bool occupied[TABLE_SIZE];
    int collisionCount;

public:
    LinearProbingHashTable() : collisionCount(0) {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i] = "";
            occupied[i] = false;
        }
    }

    bool insert(const string &key) {
        int start = hashIndex(key);
        for (int step = 0; step < TABLE_SIZE; ++step) {
            int index = (start + step) % TABLE_SIZE;
            if (!occupied[index]) {
                table[index] = key;
                occupied[index] = true;
                cout << "Inserted \"" << key << "\" at slot " << index;
                if (step > 0) cout << " after " << step << " probe(s)";
                cout << '\n';
                return true;
            }
            ++collisionCount;
            cout << "Collision at slot " << index << " for \"" << key << "\"\n";
        }
        cout << "Table is full. Could not insert " << key << '\n';
        return false;
    }

    void display() const {
        cout << "\nLINEAR PROBING TABLE\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << i << ": ";
            if (occupied[i]) cout << table[i];
            else cout << "<EMPTY>";
            cout << '\n';
        }
        cout << "Insertion collisions: " << collisionCount << '\n';
    }

    int collisions() const { return collisionCount; }
};

struct BSTNode {
    int key;
    BSTNode *left;
    BSTNode *right;
    BSTNode(int value) : key(value), left(NULL), right(NULL) {}
};

class BinarySearchTree {
private:
    BSTNode *root;

    BSTNode *insertNode(BSTNode *node, int key) {
        if (!node) return new BSTNode(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        return node;
    }

    bool searchNode(BSTNode *node, int key) const {
        if (!node) return false;
        if (node->key == key) return true;
        if (key < node->key) return searchNode(node->left, key);
        return searchNode(node->right, key);
    }

    BSTNode *minimumNode(BSTNode *node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    BSTNode *deleteNode(BSTNode *node, int key) {
        if (!node) return NULL;
        if (key < node->key) node->left = deleteNode(node->left, key);
        else if (key > node->key) node->right = deleteNode(node->right, key);
        else {
            if (!node->left) {
                BSTNode *rightChild = node->right;
                delete node;
                return rightChild;
            }
            if (!node->right) {
                BSTNode *leftChild = node->left;
                delete node;
                return leftChild;
            }
            BSTNode *successor = minimumNode(node->right);
            node->key = successor->key;
            node->right = deleteNode(node->right, successor->key);
        }
        return node;
    }

    void inorderNode(BSTNode *node) const {
        if (!node) return;
        inorderNode(node->left);
        cout << node->key << ' ';
        inorderNode(node->right);
    }

    void preorderNode(BSTNode *node) const {
        if (!node) return;
        cout << node->key << ' ';
        preorderNode(node->left);
        preorderNode(node->right);
    }

    void postorderNode(BSTNode *node) const {
        if (!node) return;
        postorderNode(node->left);
        postorderNode(node->right);
        cout << node->key << ' ';
    }

    int heightNode(BSTNode *node) const {
        if (!node) return -1;
        int leftHeight = heightNode(node->left);
        int rightHeight = heightNode(node->right);
        return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }

    void displayNode(BSTNode *node, int level) const {
        if (!node) return;
        displayNode(node->right, level + 1);
        for (int i = 0; i < level; ++i) cout << "    ";
        cout << node->key << '\n';
        displayNode(node->left, level + 1);
    }

    void destroy(BSTNode *node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(NULL) {}
    ~BinarySearchTree() { destroy(root); }

    void insert(int key) { root = insertNode(root, key); }
    bool search(int key) const { return searchNode(root, key); }
    void remove(int key) { root = deleteNode(root, key); }
    void inorder() const { inorderNode(root); cout << '\n'; }
    void preorder() const { preorderNode(root); cout << '\n'; }
    void postorder() const { postorderNode(root); cout << '\n'; }
    int height() const { return heightNode(root); }

    int minimum() const {
        BSTNode *node = minimumNode(root);
        return node ? node->key : -1;
    }

    int maximum() const {
        BSTNode *node = root;
        if (!node) return -1;
        while (node->right) node = node->right;
        return node->key;
    }

    void display() const {
        cout << "\nBST structure (right subtree appears above):\n";
        displayNode(root, 0);
    }
};

struct EdgeNode {
    int vertex;
    int weight;
    EdgeNode *next;
    EdgeNode(int v, int w) : vertex(v), weight(w), next(NULL) {}
};

class Graph {
private:
    EdgeNode *adj[VERTICES];
    string names[VERTICES];

    void addDirected(int from, int to, int weight) {
        EdgeNode *node = new EdgeNode(to, weight);
        node->next = adj[from];
        adj[from] = node;
    }

    void sortNeighboursByName(int list[], int count) const {
        for (int i = 0; i < count - 1; ++i) {
            for (int j = 0; j < count - i - 1; ++j) {
                if (names[list[j]] > names[list[j + 1]]) {
                    int temp = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = temp;
                }
            }
        }
    }

    int getSortedNeighbours(int vertex, int output[]) const {
        int count = 0;
        EdgeNode *current = adj[vertex];
        while (current) {
            output[count++] = current->vertex;
            current = current->next;
        }
        sortNeighboursByName(output, count);
        return count;
    }

    void dfsVisit(int vertex, bool visited[]) const {
        visited[vertex] = true;
        cout << vertex << " (" << names[vertex] << ")  ";
        int neighbours[VERTICES];
        int count = getSortedNeighbours(vertex, neighbours);
        for (int i = 0; i < count; ++i) {
            if (!visited[neighbours[i]]) dfsVisit(neighbours[i], visited);
        }
    }

public:
    Graph() {
        for (int i = 0; i < VERTICES; ++i) adj[i] = NULL;

        // Illustrative Haripur-area locations and sample road distances.
        // Verify/replace each weight using Google Maps before final submission.
        names[0] = "DHQ Hospital Haripur";
        names[1] = "Haripur Bus Stand";
        names[2] = "Haripur Main Bazaar";
        names[3] = "University of Haripur";
        names[4] = "Khalabat Township";
        names[5] = "Khanpur Dam";
        names[6] = "Tarbela Dam Viewpoint";

        addRoad(0, 1, 2);
        addRoad(0, 2, 1);
        addRoad(1, 2, 2);
        addRoad(1, 3, 8);
        addRoad(2, 3, 7);
        addRoad(2, 4, 6);
        addRoad(3, 4, 5);
        addRoad(3, 5, 18);
        addRoad(4, 5, 15);
        addRoad(4, 6, 20);
        addRoad(5, 6, 12);
    }

    ~Graph() {
        for (int i = 0; i < VERTICES; ++i) {
            EdgeNode *current = adj[i];
            while (current) {
                EdgeNode *next = current->next;
                delete current;
                current = next;
            }
        }
    }

    void addRoad(int a, int b, int weight) {
        addDirected(a, b, weight);
        addDirected(b, a, weight);
    }

    const string &name(int vertex) const { return names[vertex]; }

    void displayLocations() const {
        cout << "\nLOCATION INDEX\n";
        for (int i = 0; i < VERTICES; ++i)
            cout << i << " = " << names[i] << '\n';
    }

    void displayAdjacency() const {
        cout << "\nUNDIRECTED WEIGHTED ADJACENCY LIST\n";
        for (int i = 0; i < VERTICES; ++i) {
            cout << i << " (" << names[i] << "): ";
            EdgeNode *current = adj[i];
            while (current) {
                cout << current->vertex << " (" << names[current->vertex]
                     << ", " << current->weight << " km)  ";
                current = current->next;
            }
            cout << '\n';
        }
    }

    void bfs(int start) const {
        bool visited[VERTICES] = {false};
        int queue[VERTICES];
        int front = 0, rear = 0;
        int neighbours[VERTICES];

        visited[start] = true;
        queue[rear++] = start;
        cout << "\nBFS starting at " << start << ":\n";

        while (front < rear) {
            int current = queue[front++];
            cout << current << " (" << names[current] << ")  ";
            int count = getSortedNeighbours(current, neighbours);
            for (int i = 0; i < count; ++i) {
                int next = neighbours[i];
                if (!visited[next]) {
                    visited[next] = true;
                    queue[rear++] = next;
                }
            }
        }
        cout << '\n';
    }

    void dfs(int start) const {
        bool visited[VERTICES] = {false};
        cout << "\nDFS starting at " << start << ":\n";
        dfsVisit(start, visited);
        cout << '\n';
    }

    void copyMatrix(int matrix[VERTICES][VERTICES]) const {
        for (int i = 0; i < VERTICES; ++i)
            for (int j = 0; j < VERTICES; ++j)
                matrix[i][j] = 0;

        for (int i = 0; i < VERTICES; ++i) {
            EdgeNode *current = adj[i];
            while (current) {
                matrix[i][current->vertex] = current->weight;
                current = current->next;
            }
        }
    }
};

struct HeapItem {
    int distance;
    int vertex;
};

class MinHeap {
private:
    HeapItem items[MAX_HEAP];
    int count;

    bool smaller(const HeapItem &a, const HeapItem &b) const {
        if (a.distance != b.distance) return a.distance < b.distance;
        return a.vertex < b.vertex;
    }

    void swapItems(int a, int b) {
        HeapItem temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (!smaller(items[index], items[parent])) break;
            swapItems(index, parent);
            index = parent;
        }
    }

    void siftDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;
            if (left < count && smaller(items[left], items[smallest]))
                smallest = left;
            if (right < count && smaller(items[right], items[smallest]))
                smallest = right;
            if (smallest == index) break;
            swapItems(index, smallest);
            index = smallest;
        }
    }

public:
    MinHeap() : count(0) {}

    bool empty() const { return count == 0; }

    void insert(int distance, int vertex, bool showState = false) {
        if (count >= MAX_HEAP) {
            cout << "Heap capacity reached.\n";
            return;
        }
        items[count].distance = distance;
        items[count].vertex = vertex;
        siftUp(count);
        ++count;
        if (showState) {
            cout << "Heap after INSERT(" << distance << ", vertex "
                 << vertex << "): ";
            display();
        }
    }

    HeapItem extractMin(bool showState = false) {
        HeapItem result = {-1, -1};
        if (empty()) return result;
        result = items[0];
        items[0] = items[count - 1];
        --count;
        if (count > 0) siftDown(0);
        if (showState) {
            cout << "Heap after EXTRACT-MIN(" << result.distance
                 << ", vertex " << result.vertex << "): ";
            display();
        }
        return result;
    }

    void display() const {
        cout << "[ ";
        for (int i = 0; i < count; ++i)
            cout << "(" << items[i].distance << ",v" << items[i].vertex << ") ";
        cout << "]\n";
    }
};

void dijkstra(const Graph &graph, int start, int destination) {
    int distance[VERTICES];
    int predecessor[VERTICES];
    bool settled[VERTICES] = {false};

    for (int i = 0; i < VERTICES; ++i) {
        distance[i] = INF;
        predecessor[i] = -1;
    }

    MinHeap heap;
    distance[start] = 0;
    heap.insert(0, start, true);
    int displayedOperations = 1;

    int matrix[VERTICES][VERTICES];
    graph.copyMatrix(matrix);

    while (!heap.empty()) {
        HeapItem item = heap.extractMin(displayedOperations < 5);
        if (displayedOperations < 5) ++displayedOperations;

        int u = item.vertex;
        if (item.distance > distance[u]) continue;
        if (settled[u]) continue;
        settled[u] = true;

        for (int v = 0; v < VERTICES; ++v) {
            if (matrix[u][v] > 0 && !settled[v]) {
                int candidate = distance[u] + matrix[u][v];
                if (candidate < distance[v]) {
                    distance[v] = candidate;
                    predecessor[v] = u;
                    heap.insert(candidate, v, displayedOperations < 5);
                    if (displayedOperations < 5) ++displayedOperations;
                }
            }
        }
    }

    cout << "\nDIJKSTRA SHORTEST DISTANCES FROM VERTEX " << start << '\n';
    for (int i = 0; i < VERTICES; ++i) {
        cout << i << " (" << graph.name(i) << "): ";
        if (distance[i] == INF) cout << "unreachable\n";
        else cout << distance[i] << " km\n";
    }

    cout << "\nShortest path to destination " << destination
         << " (" << graph.name(destination) << "):\n";
    if (distance[destination] == INF) {
        cout << "No route exists.\n";
        return;
    }

    int path[VERTICES];
    int length = 0;
    int current = destination;
    while (current != -1 && length < VERTICES) {
        path[length++] = current;
        current = predecessor[current];
    }

    for (int i = length - 1; i >= 0; --i) {
        cout << path[i] << " (" << graph.name(path[i]) << ')';
        if (i > 0) cout << " -> ";
    }
    cout << "\nTotal distance: " << distance[destination] << " km\n";
}

class DependencyGraph {
private:
    static const int N = 6;
    string course[N];
    int matrix[N][N];

public:
    DependencyGraph() {
        course[0] = "Programming Fundamentals";
        course[1] = "Object Oriented Programming";
        course[2] = "Data Structures";
        course[3] = "Database Systems";
        course[4] = "Algorithms";
        course[5] = "Software Engineering";

        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                matrix[i][j] = 0;

        addEdge(0, 1);
        addEdge(0, 3);
        addEdge(1, 2);
        addEdge(1, 5);
        addEdge(2, 4);
        addEdge(3, 5);
        addEdge(4, 5);
    }

    void addEdge(int from, int to) {
        matrix[from][to] = 1;
    }

    bool topologicalSort(bool display = true) const {
        int indegree[N] = {0};
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                if (matrix[i][j]) ++indegree[j];

        cout << "\nInitial indegrees:\n";
        for (int i = 0; i < N; ++i)
            cout << course[i] << ": " << indegree[i] << '\n';

        int queue[N];
        int front = 0, rear = 0;
        for (int i = 0; i < N; ++i)
            if (indegree[i] == 0) queue[rear++] = i;

        int order[N];
        int processed = 0;

        while (front < rear) {
            int current = queue[front++];
            order[processed++] = current;

            for (int next = 0; next < N; ++next) {
                if (matrix[current][next]) {
                    --indegree[next];
                    if (indegree[next] == 0) queue[rear++] = next;
                }
            }
        }

        if (display) {
            if (processed == N) {
                cout << "\nValid topological ordering:\n";
                for (int i = 0; i < processed; ++i) {
                    cout << course[order[i]];
                    if (i + 1 < processed) cout << " -> ";
                }
                cout << '\n';
            } else {
                cout << "\nCycle detected. No valid topological ordering exists.\n";
                cout << "Processed " << processed << " out of " << N
                     << " vertices.\n";
            }
        }
        return processed == N;
    }

    void demonstrateCycle() {
        cout << "\nAdding reverse edge to create a cycle:\n";
        cout << "Original edge: Programming Fundamentals -> OOP\n";
        cout << "Added edge: OOP -> Programming Fundamentals\n";
        addEdge(1, 0);
        bool valid = topologicalSort(true);
        cout << (valid ? "No cycle detected.\n" : "Cycle successfully detected.\n");
    }

    void displayEdges() const {
        cout << "\nCOURSE DEPENDENCIES\n";
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                if (matrix[i][j])
                    cout << course[i] << " -> " << course[j] << '\n';
    }
};

void runHashing() {
    const string keys[10] = {
        "Home of Ahmer Ebad Jahangiri",
        "University of Haripur",
        "DHQ Hospital Haripur",
        "Haripur Main Bazaar",
        "Haripur Bus Stand",
        "Khalabat Township",
        "Khanpur Dam",
        "Tarbela Dam",
        "Haripur Public Library",
        "Haripur Sports Complex"
    };

    cout << "\n========== PART 1: HASHING ==========\n";
    cout << "RR = 17, table size = 11 + (17 mod 5) = "
         << TABLE_SIZE << '\n';
    cout << "Hash function: (ASCII sum of key + 17) mod 13\n";

    cout << "\nHash index calculations:\n";
    for (int i = 0; i < 10; ++i) {
        int sum = 0;
        for (int j = 0; j < (int)keys[i].length(); ++j)
            sum += (unsigned char)keys[i][j];
        cout << keys[i] << "\nASCII sum = " << sum
             << ", index = (" << sum << " + 17) mod "
             << TABLE_SIZE << " = " << hashIndex(keys[i]) << "\n\n";
    }

    ChainingHashTable chaining;
    for (int i = 0; i < 10; ++i) chaining.insert(keys[i]);
    chaining.display();

    cout << "\nSearch existing key: " << keys[0] << '\n';
    cout << (chaining.search(keys[0]) ? "Key found.\n" : "Key not found.\n");
    cout << "Search missing key: " << "Non Existing Place" << '\n';
    cout << (chaining.search("Non Existing Place") ? "Key found.\n" : "Key not found.\n");

    cout << "\nDeleting: " << keys[2] << '\n';
    cout << (chaining.remove(keys[2]) ? "Deleted successfully.\n" : "Key not found.\n");
    chaining.display();

    LinearProbingHashTable probing;
    cout << "\nLINEAR PROBING INSERTIONS\n";
    for (int i = 0; i < 10; ++i) probing.insert(keys[i]);
    probing.display();

    cout << "\nComparison: chaining stores colliding keys in linked lists at the same\n";
    cout << "index. Linear probing searches the next available slot, so clusters\n";
    cout << "may form. The collision count printed above is based on this key set.\n";
}

void runBST() {
    cout << "\n========== PART 2: BINARY SEARCH TREE ==========\n";
    int keys[10];
    cout << "Generated keys: ";
    for (int i = 0; i < 10; ++i) {
        keys[i] = (RR + 13 * i) % 100;
        cout << keys[i] << ' ';
    }
    cout << "\n";

    BinarySearchTree tree;
    for (int i = 0; i < 10; ++i) {
        cout << "Inserting " << keys[i] << '\n';
        tree.insert(keys[i]);
    }

    tree.display();
    cout << "Inorder   : "; tree.inorder();
    cout << "Preorder  : "; tree.preorder();
    cout << "Postorder : "; tree.postorder();
    cout << "Tree height (edges): " << tree.height() << '\n';
    cout << "Smallest key: " << tree.minimum() << '\n';
    cout << "Largest key : " << tree.maximum() << '\n';

    int key5 = keys[5];
    cout << "Searching key_5 (" << key5 << "): "
         << (tree.search(key5) ? "found\n" : "not found\n");

    cout << "\nDeleting root key_0 (" << keys[0] << ") using BST procedure.\n";
    tree.remove(keys[0]);
    tree.display();
    cout << "Updated inorder: ";
    tree.inorder();
}

void runGraph() {
    cout << "\n========== PART 3: GRAPH, BFS AND DFS ==========\n";
    Graph graph;
    graph.displayLocations();
    graph.displayAdjacency();

    const int start = RR % 7;
    cout << "\nPersonalized start vertex = 17 mod 7 = " << start << '\n';
    graph.bfs(start);
    graph.dfs(start);

    cout << "\nNOTE: Replace the sample road weights in Graph() with the\n";
    cout << "actual Google Maps driving distances and capture your own evidence.\n";
}

void runDijkstra() {
    cout << "\n========== PART 4: DIJKSTRA AND OWN MIN-HEAP ==========\n";
    Graph graph;
    const int start = RR % 7;
    const int destination = (RR + 3) % 7;
    cout << "Start vertex = " << start << '\n';
    cout << "Destination vertex = " << destination << '\n';
    dijkstra(graph, start, destination);
}

void runTopological() {
    cout << "\n========== PART 5: TOPOLOGICAL SORTING ==========\n";
    DependencyGraph dependencies;
    dependencies.displayEdges();
    cout << "\nKahn's algorithm on the acyclic dependency graph:\n";
    dependencies.topologicalSort(true);
    dependencies.demonstrateCycle();
}

void showMenu() {
    cout << "\n================ ASSIGNMENT 4 MENU ================\n";
    cout << "1. Hash tables (chaining and linear probing)\n";
    cout << "2. Binary Search Tree\n";
    cout << "3. Graph, BFS and DFS\n";
    cout << "4. Dijkstra using own min-heap\n";
    cout << "5. Topological sorting and cycle detection\n";
    cout << "6. Run all practical components\n";
    cout << "0. Exit\n";
    cout << "Select an option: ";
}

int main() {
    showBanner();
    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a menu number.\n";
            continue;
        }

        switch (choice) {
            case 1: runHashing(); break;
            case 2: runBST(); break;
            case 3: runGraph(); break;
            case 4: runDijkstra(); break;
            case 5: runTopological(); break;
            case 6:
                runHashing();
                runBST();
                runGraph();
                runDijkstra();
                runTopological();
                break;
            case 0:
                cout << "Thank you. Assignment 4 program closed.\n";
                break;
            default:
                cout << "Invalid option. Select from 0 to 6.\n";
        }
    } while (choice != 0);

    return 0;
}
