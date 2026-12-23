#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <climits>
using namespace std;

// ============================================================
// DSA ASSIGNMENT 4 - UNIVERSITY OF HARIPUR
// Student: Afzaal Ahmed
// Roll No: F24-0675
// RR = 75, T = 7, U = 5
//
// IMPORTANT:
// The road distances below are SAMPLE VALUES for testing.
// Before submission, replace them with distances measured by
// you on Google Maps and take your own original screenshots.
// ============================================================

const int RR = 75;
const int T = 7;
const int U = 5;
const int HASH_SIZE = 11;
const int V = 7;

void showBanner()
{
    time_t now = time(0);
    tm* local = localtime(&now);
    char dateText[30], timeText[30];

    strftime(dateText, sizeof(dateText), "%d-%m-%Y", local);
    strftime(timeText, sizeof(timeText), "%I:%M:%S %p", local);

    cout << "\n========================================================\n";
    cout << "          DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT 4\n";
    cout << "Student Name : Afzaal Ahmed\n";
    cout << "Roll Number  : F24-0675\n";
    cout << "Date         : " << dateText << "\n";
    cout << "Time         : " << timeText << "\n";
    cout << "========================================================\n";
}

int hashFunction(const string& key)
{
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++)
        sum += (int)key[i];

    return (sum + RR) % HASH_SIZE;
}

// ============================================================
// PART 1A: HASHING USING SEPARATE CHAINING
// ============================================================

struct HashNode
{
    string key;
    HashNode* next;

    HashNode(string value)
    {
        key = value;
        next = NULL;
    }
};

class ChainingHash
{
private:
    HashNode* table[HASH_SIZE];
    int count;

public:
    ChainingHash()
    {
        count = 0;
        for (int i = 0; i < HASH_SIZE; i++)
            table[i] = NULL;
    }

    void insert(const string& key)
    {
        int index = hashFunction(key);
        HashNode* current = table[index];

        while (current != NULL)
        {
            if (current->key == key)
            {
                cout << "Duplicate key not inserted: " << key << "\n";
                return;
            }
            current = current->next;
        }

        if (table[index] != NULL)
        {
            cout << "Collision: \"" << key
                 << "\" shares index " << index << " with existing key(s).\n";
        }

        HashNode* node = new HashNode(key);
        node->next = table[index];
        table[index] = node;
        count++;

        cout << "Inserted: " << key << " at index " << index << "\n";
    }

    bool search(const string& key)
    {
        int index = hashFunction(key);
        HashNode* current = table[index];

        while (current != NULL)
        {
            if (current->key == key)
                return true;
            current = current->next;
        }
        return false;
    }

    bool remove(const string& key)
    {
        int index = hashFunction(key);
        HashNode* current = table[index];
        HashNode* previous = NULL;

        while (current != NULL)
        {
            if (current->key == key)
            {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                count--;
                return true;
            }

            previous = current;
            current = current->next;
        }
        return false;
    }

    void display()
    {
        cout << "\n--- HASH TABLE: SEPARATE CHAINING ---\n";
        for (int i = 0; i < HASH_SIZE; i++)
        {
            cout << "[" << setw(2) << i << "] -> ";
            HashNode* current = table[i];

            if (current == NULL)
                cout << "EMPTY";

            while (current != NULL)
            {
                cout << current->key;
                if (current->next != NULL)
                    cout << " -> ";
                current = current->next;
            }
            cout << "\n";
        }
    }

    void showLoadFactor()
    {
        cout << "Stored keys: " << count << "\n";
        cout << "Hash table size: " << HASH_SIZE << "\n";
        cout << "Load factor = " << count << " / " << HASH_SIZE
             << " = " << fixed << setprecision(3)
             << (double)count / HASH_SIZE << "\n";
    }

    ~ChainingHash()
    {
        for (int i = 0; i < HASH_SIZE; i++)
        {
            HashNode* current = table[i];
            while (current != NULL)
            {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

// ============================================================
// PART 1B: HASHING USING LINEAR PROBING
// ============================================================

class LinearProbingHash
{
private:
    string table[HASH_SIZE];
    bool occupied[HASH_SIZE];
    int collisions;

public:
    LinearProbingHash()
    {
        collisions = 0;
        for (int i = 0; i < HASH_SIZE; i++)
            occupied[i] = false;
    }

    void insert(const string& key)
    {
        int start = hashFunction(key);

        for (int step = 0; step < HASH_SIZE; step++)
        {
            int index = (start + step) % HASH_SIZE;

            if (!occupied[index])
            {
                table[index] = key;
                occupied[index] = true;
                cout << "Inserted \"" << key << "\" at index "
                     << index << " (home index " << start << ")\n";
                return;
            }

            collisions++;
            cout << "Collision for \"" << key << "\" at occupied index "
                 << index << "\n";
        }

        cout << "Table is full. Could not insert: " << key << "\n";
    }

    void display()
    {
        cout << "\n--- HASH TABLE: LINEAR PROBING ---\n";
        for (int i = 0; i < HASH_SIZE; i++)
        {
            cout << "[" << setw(2) << i << "] ";
            if (occupied[i])
                cout << table[i];
            else
                cout << "EMPTY";
            cout << "\n";
        }
        cout << "Total insertion collisions: " << collisions << "\n";
    }
};

string placeKeys[10] =
{
    "Home of Afzaal Ahmed",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Haripur Main Bazaar",
    "General Bus Stand Haripur",
    "Haripur Public Library",
    "Khalabat Township",
    "Haripur Sports Complex",
    "Khanpur Dam",
    "Tarbela Dam Viewpoint"
};

void runHashing()
{
    cout << "\n================ PART 1: HASHING ================\n";
    cout << "RR = " << RR << "\n";
    cout << "m = 11 + (RR mod 5) = 11 + (75 mod 5) = "
         << HASH_SIZE << "\n";

    cout << "\nHash calculations and insertion:\n";
    ChainingHash chaining;

    for (int i = 0; i < 10; i++)
    {
        cout << "ASCII hash index of \"" << placeKeys[i] << "\" = "
             << hashFunction(placeKeys[i]) << "\n";
        chaining.insert(placeKeys[i]);
    }

    chaining.display();

    cout << "\nSearch existing key:\n";
    cout << placeKeys[2] << " : "
         << (chaining.search(placeKeys[2]) ? "FOUND" : "NOT FOUND") << "\n";

    cout << "\nSearch non-existing key:\n";
    cout << "Unknown Place : "
         << (chaining.search("Unknown Place") ? "FOUND" : "NOT FOUND") << "\n";

    cout << "\nDelete an existing key:\n";
    cout << "Deleting \"" << placeKeys[4] << "\" ... ";
    cout << (chaining.remove(placeKeys[4]) ? "DELETED\n" : "NOT FOUND\n");
    chaining.display();
    chaining.showLoadFactor();

    cout << "\n--- Linear Probing Insertion ---\n";
    LinearProbingHash linear;
    for (int i = 0; i < 10; i++)
        linear.insert(placeKeys[i]);

    linear.display();

    cout << "\nComparison:\n";
    cout << "Chaining stores colliding keys in linked lists at the same index.\n";
    cout << "Linear probing searches the next available array position.\n";
    cout << "Compare the displayed collision count for your selected keys.\n";
}

// ============================================================
// PART 2: BINARY SEARCH TREE
// ============================================================

struct TreeNode
{
    int key;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int value)
    {
        key = value;
        left = right = NULL;
    }
};

class BST
{
private:
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, int key)
    {
        if (node == NULL)
            return new TreeNode(key);

        if (key < node->key)
            node->left = insertNode(node->left, key);
        else if (key > node->key)
            node->right = insertNode(node->right, key);

        return node;
    }

    bool searchNode(TreeNode* node, int key)
    {
        if (node == NULL)
            return false;
        if (node->key == key)
            return true;
        if (key < node->key)
            return searchNode(node->left, key);
        return searchNode(node->right, key);
    }

    void inorderNode(TreeNode* node)
    {
        if (node == NULL) return;
        inorderNode(node->left);
        cout << node->key << " ";
        inorderNode(node->right);
    }

    void preorderNode(TreeNode* node)
    {
        if (node == NULL) return;
        cout << node->key << " ";
        preorderNode(node->left);
        preorderNode(node->right);
    }

    void postorderNode(TreeNode* node)
    {
        if (node == NULL) return;
        postorderNode(node->left);
        postorderNode(node->right);
        cout << node->key << " ";
    }

    int heightNode(TreeNode* node)
    {
        if (node == NULL) return -1;
        int leftHeight = heightNode(node->left);
        int rightHeight = heightNode(node->right);
        return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }

    TreeNode* minimumNode(TreeNode* node)
    {
        while (node != NULL && node->left != NULL)
            node = node->left;
        return node;
    }

    TreeNode* maximumNode(TreeNode* node)
    {
        while (node != NULL && node->right != NULL)
            node = node->right;
        return node;
    }

    TreeNode* deleteNode(TreeNode* node, int key)
    {
        if (node == NULL) return NULL;

        if (key < node->key)
            node->left = deleteNode(node->left, key);
        else if (key > node->key)
            node->right = deleteNode(node->right, key);
        else
        {
            if (node->left == NULL)
            {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL)
            {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }

            TreeNode* successor = minimumNode(node->right);
            node->key = successor->key;
            node->right = deleteNode(node->right, successor->key);
        }
        return node;
    }

    void displayTree(TreeNode* node, int space)
    {
        if (node == NULL) return;

        space += 6;
        displayTree(node->right, space);

        cout << "\n";
        for (int i = 6; i < space; i++)
            cout << " ";
        cout << node->key << "\n";

        displayTree(node->left, space);
    }

    void destroy(TreeNode* node)
    {
        if (node == NULL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() { root = NULL; }

    void insert(int key) { root = insertNode(root, key); }
    bool search(int key) { return searchNode(root, key); }
    void inorder() { inorderNode(root); }
    void preorder() { preorderNode(root); }
    void postorder() { postorderNode(root); }
    int height() { return heightNode(root); }

    int minimum()
    {
        TreeNode* node = minimumNode(root);
        return node == NULL ? -1 : node->key;
    }

    int maximum()
    {
        TreeNode* node = maximumNode(root);
        return node == NULL ? -1 : node->key;
    }

    void remove(int key) { root = deleteNode(root, key); }

    void display()
    {
        if (root == NULL)
            cout << "Tree is empty.\n";
        else
            displayTree(root, 0);
    }

    ~BST() { destroy(root); }
};

void runBST()
{
    cout << "\n================ PART 2: BST ================\n";

    int keys[10];
    cout << "Generated BST keys:\n";
    for (int i = 0; i < 10; i++)
    {
        keys[i] = (RR + 13 * i) % 100;
        cout << "key_" << i << " = (" << RR << " + 13 * "
             << i << ") mod 100 = " << keys[i] << "\n";
    }

    BST tree;
    cout << "\nInserting keys in required order:\n";
    for (int i = 0; i < 10; i++)
    {
        tree.insert(keys[i]);
        cout << "Inserted " << keys[i] << "\n";
    }

    cout << "\nBST structure (sideways; root is shown in the middle):\n";
    tree.display();

    cout << "\nInorder traversal: ";
    tree.inorder();
    cout << "\nPreorder traversal: ";
    tree.preorder();
    cout << "\nPostorder traversal: ";
    tree.postorder();

    cout << "\n\nTree height (edges): " << tree.height() << "\n";
    cout << "Smallest key: " << tree.minimum() << "\n";
    cout << "Largest key: " << tree.maximum() << "\n";

    cout << "\nSearch key_5 (" << keys[5] << "): "
         << (tree.search(keys[5]) ? "FOUND" : "NOT FOUND") << "\n";

    cout << "\nDeleting root key_0 (" << keys[0]
         << ") using inorder successor...\n";
    tree.remove(keys[0]);

    cout << "\nUpdated BST:\n";
    tree.display();

    cout << "\nUpdated inorder traversal: ";
    tree.inorder();
    cout << "\n";
}

// ============================================================
// PART 3: UNDIRECTED WEIGHTED GRAPH, BFS AND DFS
// ============================================================

struct Edge
{
    int to;
    double weight;
    Edge* next;

    Edge(int destination, double distance)
    {
        to = destination;
        weight = distance;
        next = NULL;
    }
};

class WeightedGraph
{
private:
    Edge* head[V];
    string names[V];

    void getSortedNeighbours(int vertex, int result[], int& count)
    {
        count = 0;
        Edge* current = head[vertex];

        while (current != NULL)
        {
            result[count++] = current->to;
            current = current->next;
        }

        // Insertion sort by alphabetical location name.
        for (int i = 1; i < count; i++)
        {
            int value = result[i];
            int j = i - 1;

            while (j >= 0 && names[result[j]] > names[value])
            {
                result[j + 1] = result[j];
                j--;
            }
            result[j + 1] = value;
        }
    }

    void dfsVisit(int vertex, bool visited[])
    {
        visited[vertex] = true;
        cout << vertex << " (" << names[vertex] << ") ";

        int neighbours[V], count;
        getSortedNeighbours(vertex, neighbours, count);

        for (int i = 0; i < count; i++)
        {
            int next = neighbours[i];
            if (!visited[next])
                dfsVisit(next, visited);
        }
    }

public:
    WeightedGraph()
    {
        for (int i = 0; i < V; i++)
            head[i] = NULL;

        names[0] = "University of Haripur";
        names[1] = "DHQ Hospital Haripur";
        names[2] = "Haripur Main Bazaar";
        names[3] = "General Bus Stand Haripur";
        names[4] = "Khalabat Township";
        names[5] = "Haripur Public Library";
        names[6] = "Khanpur Dam";
    }

    void addEdge(int a, int b, double weight)
    {
        if (a < 0 || a >= V || b < 0 || b >= V || a == b || weight <= 0)
            return;

        // Avoid duplicate undirected connections.
        if (findEdge(a, b) || findEdge(b, a))
            return;

        Edge* first = new Edge(b, weight);
        first->next = head[a];
        head[a] = first;

        Edge* second = new Edge(a, weight);
        second->next = head[b];
        head[b] = second;
    }

    bool findEdge(int a, int b)
    {
        Edge* current = head[a];
        while (current != NULL)
        {
            if (current->to == b) return true;
            current = current->next;
        }
        return false;
    }

    string getName(int vertex) { return names[vertex]; }

    void displayVertices()
    {
        cout << "\n--- SEVEN GRAPH LOCATIONS ---\n";
        for (int i = 0; i < V; i++)
            cout << i << " : " << names[i] << "\n";
    }

    void displayAdjacencyList()
    {
        cout << "\n--- WEIGHTED ADJACENCY LIST ---\n";
        for (int i = 0; i < V; i++)
        {
            cout << i << " (" << names[i] << ") : ";
            Edge* current = head[i];

            while (current != NULL)
            {
                cout << current->to << " (" << names[current->to]
                     << ", " << current->weight << " km)";
                if (current->next != NULL) cout << " -> ";
                current = current->next;
            }
            cout << "\n";
        }
    }

    void bfs(int start)
    {
        bool visited[V] = { false };
        int queue[V], front = 0, rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        cout << "\nBFS starting at vertex " << start << ":\n";
        while (front < rear)
        {
            int current = queue[front++];
            cout << current << " (" << names[current] << ") ";

            int neighbours[V], count;
            getSortedNeighbours(current, neighbours, count);

            for (int i = 0; i < count; i++)
            {
                int next = neighbours[i];
                if (!visited[next])
                {
                    visited[next] = true;
                    queue[rear++] = next;
                }
            }
        }
        cout << "\n";
    }

    void dfs(int start)
    {
        bool visited[V] = { false };
        cout << "\nDFS starting at vertex " << start << ":\n";
        dfsVisit(start, visited);
        cout << "\n";
    }

    Edge* getHead(int vertex) { return head[vertex]; }

    ~WeightedGraph()
    {
        for (int i = 0; i < V; i++)
        {
            Edge* current = head[i];
            while (current != NULL)
            {
                Edge* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

// ============================================================
// PART 4: OWN BINARY MIN-HEAP AND DIJKSTRA
// ============================================================

struct HeapItem
{
    double distance;
    int vertex;
};

class MinHeap
{
private:
    HeapItem heap[500];
    int size;
    int shownOperations;

    bool smaller(const HeapItem& a, const HeapItem& b)
    {
        if (a.distance < b.distance) return true;
        if (a.distance > b.distance) return false;
        return a.vertex < b.vertex;
    }

    void swapItems(int a, int b)
    {
        HeapItem temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void printHeap(const string& operation)
    {
        if (shownOperations >= 5) return;

        shownOperations++;
        cout << "\nHeap operation " << shownOperations
             << ": " << operation << "\n";
        cout << "Heap array: ";

        if (size == 0)
            cout << "EMPTY";

        for (int i = 0; i < size; i++)
            cout << "[" << heap[i].vertex << ", "
                 << fixed << setprecision(2) << heap[i].distance << "] ";

        cout << "\n";
    }

public:
    MinHeap()
    {
        size = 0;
        shownOperations = 0;
    }

    bool empty() { return size == 0; }

    void insert(double distance, int vertex)
    {
        if (size >= 500) return;

        HeapItem item;
        item.distance = distance;
        item.vertex = vertex;

        heap[size] = item;
        int current = size;
        size++;

        while (current > 0)
        {
            int parent = (current - 1) / 2;
            if (smaller(heap[current], heap[parent]))
            {
                swapItems(current, parent);
                current = parent;
            }
            else
                break;
        }

        printHeap("insert(" + to_string(vertex) + ", " +
                  to_string(distance) + ")");
    }

    HeapItem extractMin()
    {
        HeapItem result = heap[0];
        heap[0] = heap[size - 1];
        size--;

        int current = 0;
        while (true)
        {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int smallest = current;

            if (left < size && smaller(heap[left], heap[smallest]))
                smallest = left;
            if (right < size && smaller(heap[right], heap[smallest]))
                smallest = right;

            if (smallest != current)
            {
                swapItems(current, smallest);
                current = smallest;
            }
            else
                break;
        }

        printHeap("extractMin() -> vertex " + to_string(result.vertex));
        return result;
    }

    void display()
    {
        cout << "Current heap: ";
        for (int i = 0; i < size; i++)
            cout << "[" << heap[i].vertex << ", " << heap[i].distance << "] ";
        cout << "\n";
    }
};

void runDijkstra(WeightedGraph& graph)
{
    cout << "\n================ PART 4: DIJKSTRA ================\n";

    const int start = RR % 7;
    const int destination = (RR + 3) % 7;

    cout << "Personalized start vertex = " << start << "\n";
    cout << "Personalized destination vertex = " << destination << "\n";

    double distance[V];
    int predecessor[V];
    bool processed[V] = { false };

    for (int i = 0; i < V; i++)
    {
        distance[i] = 1e15;
        predecessor[i] = -1;
    }

    MinHeap heap;
    distance[start] = 0;
    heap.insert(0, start);

    cout << "\nFirst five successful heap operations are displayed above.\n";

    while (!heap.empty())
    {
        HeapItem item = heap.extractMin();
        int u = item.vertex;

        // Lazy insertion: discard outdated heap entries.
        if (item.distance > distance[u])
            continue;

        if (processed[u])
            continue;

        processed[u] = true;

        Edge* current = graph.getHead(u);
        while (current != NULL)
        {
            int v = current->to;
            double newDistance = distance[u] + current->weight;

            if (newDistance < distance[v])
            {
                distance[v] = newDistance;
                predecessor[v] = u;
                heap.insert(newDistance, v);
            }
            current = current->next;
        }
    }

    cout << "\n--- SHORTEST DISTANCES FROM START VERTEX ---\n";
    for (int i = 0; i < V; i++)
    {
        cout << start << " to " << i << " (" << graph.getName(i) << ") = ";
        if (distance[i] >= 1e14)
            cout << "UNREACHABLE\n";
        else
            cout << fixed << setprecision(2) << distance[i] << " km\n";
    }

    cout << "\n--- SHORTEST PATH TO DESTINATION ---\n";
    if (distance[destination] >= 1e14)
    {
        cout << "Destination is unreachable.\n";
        return;
    }

    int path[V], pathCount = 0;
    int current = destination;

    while (current != -1 && pathCount < V)
    {
        path[pathCount++] = current;
        current = predecessor[current];
    }

    for (int i = pathCount - 1; i >= 0; i--)
    {
        cout << path[i] << " (" << graph.getName(path[i]) << ")";
        if (i > 0) cout << " -> ";
    }

    cout << "\nTotal shortest distance: "
         << fixed << setprecision(2) << distance[destination] << " km\n";

    cout << "\nA min-heap efficiently selects the vertex with the smallest\n";
    cout << "tentative distance. Insert and extract-min take O(log V)\n";
    cout << "time, supporting efficient shortest-path calculation.\n";
}

// ============================================================
// PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION
// ============================================================

class DependencyGraph
{
private:
    static const int N = 6;
    string course[N];
    int matrix[N][N];

public:
    DependencyGraph()
    {
        course[0] = "Programming Fundamentals";
        course[1] = "Object Oriented Programming";
        course[2] = "Data Structures";
        course[3] = "Database Systems";
        course[4] = "Algorithms";
        course[5] = "Software Engineering";

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                matrix[i][j] = 0;

        // Initial directed acyclic graph: at least six dependencies.
        addEdge(0, 1);
        addEdge(0, 2);
        addEdge(1, 2);
        addEdge(1, 3);
        addEdge(2, 4);
        addEdge(3, 5);
        addEdge(4, 5);
    }

    void addEdge(int from, int to)
    {
        if (from >= 0 && from < N && to >= 0 && to < N)
            matrix[from][to] = 1;
    }

    void displayEdges()
    {
        cout << "\nDependency edges:\n";
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                if (matrix[i][j])
                    cout << course[i] << " -> " << course[j] << "\n";
    }

    bool topologicalSort()
    {
        int indegree[N] = { 0 };

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                if (matrix[i][j])
                    indegree[j]++;

        cout << "\nInitial indegrees:\n";
        for (int i = 0; i < N; i++)
            cout << course[i] << " : " << indegree[i] << "\n";

        int queue[N], front = 0, rear = 0;

        cout << "\nVertices with indegree zero:\n";
        for (int i = 0; i < N; i++)
        {
            if (indegree[i] == 0)
            {
                cout << course[i] << "\n";
                queue[rear++] = i;
            }
        }

        int processedCount = 0;
        int order[N];

        while (front < rear)
        {
            int u = queue[front++];
            order[processedCount++] = u;

            for (int v = 0; v < N; v++)
            {
                if (matrix[u][v])
                {
                    indegree[v]--;
                    if (indegree[v] == 0)
                        queue[rear++] = v;
                }
            }
        }

        if (processedCount != N)
        {
            cout << "\nCYCLE DETECTED: No valid topological ordering exists.\n";
            cout << "Processed vertices: " << processedCount
                 << " out of " << N << "\n";
            return false;
        }

        cout << "\nValid topological ordering:\n";
        for (int i = 0; i < processedCount; i++)
        {
            cout << course[order[i]];
            if (i < processedCount - 1) cout << " -> ";
        }
        cout << "\n";
        return true;
    }

    void run()
    {
        cout << "\n================ PART 5: TOPOLOGICAL SORT ================\n";
        displayEdges();

        cout << "\n--- KAHN'S ALGORITHM: ORIGINAL DAG ---\n";
        topologicalSort();

        cout << "\n--- CYCLE DETECTION TEST ---\n";
        cout << "Adding reverse edge: Object Oriented Programming -> Programming Fundamentals\n";
        addEdge(1, 0);

        cout << "\nUpdated dependency graph:\n";
        displayEdges();

        cout << "\nRunning topological sorting again:\n";
        topologicalSort();
    }
};

// ============================================================
// MAIN PROGRAM AND MENU
// ============================================================

int main()
{
    showBanner();

    // Sample road connections for demonstration.
    // Replace these weights with your own Google Maps measurements.
    WeightedGraph graph;

    graph.addEdge(0, 1, 2.4);
    graph.addEdge(0, 2, 1.8);
    graph.addEdge(1, 2, 2.1);
    graph.addEdge(1, 3, 3.0);
    graph.addEdge(2, 3, 2.5);
    graph.addEdge(2, 4, 4.2);
    graph.addEdge(3, 4, 1.7);
    graph.addEdge(3, 5, 3.6);
    graph.addEdge(4, 5, 2.8);
    graph.addEdge(4, 6, 5.0);
    graph.addEdge(5, 6, 2.2);

    int choice;

    do
    {
        cout << "\n\n============== ASSIGNMENT 4 MAIN MENU ==============\n";
        cout << "1. Part 1 - Hashing (Chaining and Linear Probing)\n";
        cout << "2. Part 2 - Binary Search Tree\n";
        cout << "3. Part 3 - Graph, BFS and DFS\n";
        cout << "4. Part 4 - Dijkstra and Min-Heap\n";
        cout << "5. Part 5 - Topological Sorting and Cycle Detection\n";
        cout << "6. Run All Parts\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            runHashing();
            break;

        case 2:
            runBST();
            break;

        case 3:
            cout << "\n================ PART 3: GRAPH ================\n";
            graph.displayVertices();
            graph.displayAdjacencyList();
            graph.bfs(RR % 7);
            graph.dfs(RR % 7);
            cout << "\nNOTE: Replace sample road distances with Google Maps values.\n";
            break;

        case 4:
            runDijkstra(graph);
            break;

        case 5:
        {
            DependencyGraph dependencies;
            dependencies.run();
            break;
        }

        case 6:
        {
            runHashing();
            runBST();
            cout << "\n================ PART 3: GRAPH ================\n";
            graph.displayVertices();
            graph.displayAdjacencyList();
            graph.bfs(RR % 7);
            graph.dfs(RR % 7);
            runDijkstra(graph);
            DependencyGraph dependencies;
            dependencies.run();
            break;
        }

        case 0:
            cout << "Program closed. Thank you!\n";
            break;

        default:
            cout << "Invalid choice. Select 0 to 6.\n";
        }

    } while (choice != 0);

    return 0;
}
