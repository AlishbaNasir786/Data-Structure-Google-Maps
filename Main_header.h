#pragma once
#include <iostream>
using namespace std;
template <typename T>
class Vector
{
    T* arr;
    int noOfItems;
    int capacity;

public:
    Vector()
    {
        arr = new T[10];
        noOfItems = 0;
        capacity = 10;
    }

    int size() const {
        return noOfItems;
    }

    bool empty() const {
        return noOfItems == 0;
    }

    void setSize(int x)
    {
        T* newArr = new T[x];
        for (int i = 0; i < noOfItems; i++)
            newArr[i] = arr[i];
        delete[] arr;
        arr = newArr;
        capacity = x;

    }

    void clear()
    {
        noOfItems = 0;
    }

    void resize()
    {
        T* newArr = new T[capacity * 2];
        for (int i = 0; i < noOfItems; i++)
            newArr[i] = arr[i];
        delete[] arr;
        arr = newArr;
        capacity *= 2;
    }

    void push_back(const T& x)
    {
        if (noOfItems == capacity)
            resize();
        arr[noOfItems++] = x;
    }

    void pop_back()
    {
        if (noOfItems > 0)
            noOfItems--;
    }

    void display() const
    {
        if (noOfItems == 0) {
            cout << "No Words Exist" << endl;
            return;
        }
        for (int i = 0; i < noOfItems; i++)
            cout << arr[i] << endl;
    }
    T* begin() {
        return arr; 
    }
    T* end() { 
        return arr + noOfItems;
    }

    const T* begin() const {
        return arr;
    }
    const T* end() const {
        return arr + noOfItems;
    }

    T& back() {
        return arr[noOfItems - 1];
    }

    const T& back() const {
        return arr[noOfItems - 1];
    }

    // Copy constructor
    Vector(const Vector& obj)
    {
        capacity = obj.capacity;
        noOfItems = obj.noOfItems;
        arr = new T[capacity];
        for (int i = 0; i < noOfItems; i++)
            arr[i] = obj.arr[i];
    }

    // Index operators
    T& operator[](int i)
    {
        return arr[i];
    }

    const T& operator[](int i) const
    {
        return arr[i];
    }

    // Assignment operator
    Vector& operator=(const Vector& obj)
    {
        if (this == &obj)
            return *this;

        delete[] arr;

        capacity = obj.capacity;
        noOfItems = obj.noOfItems;
        arr = new T[capacity];

        for (int i = 0; i < noOfItems; i++)
            arr[i] = obj.arr[i];

        return *this;
    }

    ~Vector()
    {
        delete[] arr;
    }
};
template <typename T>
class MinHeap
{
    T* arr;
    int capacity;
    int noOfItems;

public:

    MinHeap()
    {
        capacity = 10;
        arr = new T[capacity];
        noOfItems = 0;
    }

    void resize()
    {
        T* newArr = new T[capacity * 2];
        for (int i = 0; i < noOfItems; i++)
            newArr[i] = arr[i];
        delete[] arr;
        arr = newArr;
        capacity = capacity * 2;
    }

    bool isEmpty()
    {
        return noOfItems == 0;
    }

    int size()
    {
        return noOfItems;
    }

    bool isLess(T& a, T& b)
    {
        return a.cost < b.cost;
    }

    void heapifyUp(int idx)
    {
        while (idx > 0)
        {
            int parent = (idx - 1) / 2;
            if (isLess(arr[idx], arr[parent]))
            {
                T temp = arr[idx];
                arr[idx] = arr[parent];
                arr[parent] = temp;
                idx = parent;
            }
            else
                break;
        }
    }

    void heapifyDown(int idx)
    {
        while (true)
        {
            int left = idx * 2 + 1;
            int right = idx * 2 + 2;
            int smallest = idx;

            if (left < noOfItems && isLess(arr[left], arr[smallest]))
                smallest = left;

            if (right < noOfItems && isLess(arr[right], arr[smallest]))
                smallest = right;

            if (smallest != idx)
            {
                T temp = arr[idx];
                arr[idx] = arr[smallest];
                arr[smallest] = temp;
                idx = smallest;
            }
            else
                break;
        }
    }

    void push(T value)
    {
        if (noOfItems == capacity)
            resize();

        arr[noOfItems] = value;
        heapifyUp(noOfItems);
        noOfItems++;
    }

    T top()
    {
        return arr[0];
    }

    void pop()
    {
        if (noOfItems == 0)
            return;

        arr[0] = arr[noOfItems - 1];
        noOfItems--;
        heapifyDown(0);
    }

    void display()
    {
        for (int i = 0; i < noOfItems; i++)
        {
            cout << arr[i].cost << " ";
        }
        cout << endl;
    }
};
template <typename T>
class Node
{
public:
    T data;
    Node<T> *next, *prev;

    Node(T data)
    {
        this->data = data;
        prev = next = nullptr;
    }
};
template <typename T>
class list
{
public:
    Node<T> *head, *tail;

    list()
    {
        tail = head = nullptr;
    }

    void insertAtHead(T value)
    {
        Node<T> *newnode = new Node<T>(value);
        if (head == nullptr)
        {
            newnode->next = nullptr;
            newnode->prev = nullptr;
            head = tail = newnode;
            return;
        }
        head->prev = newnode;
        newnode->prev = nullptr;
        newnode->next = head;
        head = newnode;
    }

    // --------------------------------------------
    void insertAtTail(T value)
    {
        Node<T> *newnode = new Node<T>(value);
        if (head == nullptr)
        {
            head = tail = newnode;
            return;
        }
        tail->next = newnode;
        newnode->prev = tail;
        newnode->next = nullptr;
        tail = newnode;
    }

    // --------------------------------------------
    void insertAfter(T key, T value)
    {
        Node<T> *temp = head;
        while (temp != nullptr)
        {
            if (temp->data == key)
            {
                Node<T> *newnode = new Node<T>(value);

                newnode->next = temp->next;
                newnode->prev = temp;

                if (temp->next != nullptr)
                    temp->next->prev = newnode;

                temp->next = newnode;

                if (temp == tail)
                    tail = newnode;

                return;
            }
            temp = temp->next;
        }
    }

    // --------------------------------------------
    void deleteValue(T value)
    {
        if (head == nullptr)
            return;

        Node<T> *temp = head;

        //  delete head
        if (temp->data == value)
        {
            head = head->next;
            if (head != nullptr)
                head->prev = nullptr;
            else
                tail = nullptr;
            delete temp;
            return;
        }
        // delete middle or tail node
        while (temp != nullptr)
        {
            if (temp->data == value)
            {
                if (temp->prev != nullptr)
                    temp->prev->next = temp->next;

                if (temp->next != nullptr)
                    temp->next->prev = temp->prev;

                if (temp == tail)
                    tail = tail->prev;

                delete temp;
                return;
            }
            temp = temp->next;
        }
    }

    // --------------------------------------------
    bool search(T value)
    {
        Node<T> *temp = head;
        while (temp != nullptr)
        {
            if (temp->data == value)
                return true;
            temp = temp->next;
        }
        return false;
    }

    // --------------------------------------------
    void displayForward()
    {
        Node<T> *temp = head;
        while (temp != nullptr)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // --------------------------------------------
    void displayBackward()
    {
        Node<T> *temp = tail;
        while (temp != nullptr)
        {
            cout << temp->data << " ";
            temp = temp->prev;
        }
        cout << endl;
    }

    // --------------------------------------------
    bool isEmpty()
    {
        return head == nullptr;
    }
};
template <typename T>
class Queue {
public:
    T* arr;
    int size;
    int frontIdx;
    int rearIdx;
    int count;

    Queue(int s) {
        size = s;
        arr = new T[size];
        frontIdx = 0;
        rearIdx = -1;
        count = 0;
    }
    Queue() {
        size = 20;
        arr = new T[size];
        frontIdx = 0;
        rearIdx = -1;
        count = 0;
    }

    void resize() {
        int newSize = size * 2;
        T* newArr = new T[newSize];

        int i = frontIdx;
        int j = 0;
        int c = count;
        while (c > 0) {
            newArr[j] = arr[i];
            i = (i + 1) % size;
            j++;
            c--;
        }

        delete[] arr;
        arr = newArr;
        size = newSize;
        frontIdx = 0;
        rearIdx = count - 1;
    }

    void push(T value) {
        if (count == size) {
            resize();
        }

        rearIdx = (rearIdx + 1) % size;
        arr[rearIdx] = value;
        count++;
    }

    void pop() {
        if (count == 0) {
            return ;
        }
        frontIdx = (frontIdx + 1) % size;
        count--;
        return ;
    }

    void display() {
        if (count == 0) {
            cout << "Queue is empty" << endl;
            return;
        }

        int i = frontIdx;
        int c = count;

        while (c > 0) {
            cout << arr[i] << " -> ";
            i = (i + 1) % size;
            c--;
        }

        cout << endl;
    }

    bool empty() {
        return count == 0;
    }

    T& front() {
        return arr[frontIdx];
    }
};

class HashMap {
private: // Uses linear probing for collision resolution
    struct Entry {
        int key;
        string value;
        bool occupied;
        Entry() : key(0), value(""), occupied(false) {}
    };
    
    Entry* table;
    int capacity;
    int count;
    
    int hash(int key) const {
        return ((key % capacity) + capacity) % capacity;
    }
    
    void resize() {
        int oldCap = capacity;
        Entry* oldTable = table;
        
        capacity *= 2;
        table = new Entry[capacity];
        count = 0;
        
        for (int i = 0; i < oldCap; i++) {
            if (oldTable[i].occupied) {
                insert(oldTable[i].key, oldTable[i].value);
            }
        }
        delete[] oldTable;
    }
    
public:
    HashMap() {
        capacity = 64;
        table = new Entry[capacity];
        count = 0;
    }
    
    // Copy constructor - needed when passing HashMap by value
    HashMap(const HashMap& other) {
        capacity = other.capacity;
        count = other.count;
        table = new Entry[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = other.table[i];
        }
    }
    
    // Assignment operator
    HashMap& operator=(const HashMap& other) {
        if (this == &other) return *this;
        delete[] table;
        capacity = other.capacity;
        count = other.count;
        table = new Entry[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = other.table[i];
        }
        return *this;
    }
    
    ~HashMap() {
        delete[] table;
    }
    
    void insert(int key, const string& value) {
        if (count >= capacity * 0.7) resize();
        
        int idx = hash(key);
        while (table[idx].occupied && table[idx].key != key) {
            idx = (idx + 1) % capacity;
        }
        
        if (!table[idx].occupied) count++;
        table[idx].key = key;
        table[idx].value = value;
        table[idx].occupied = true;
    }
    
    string& operator[](int key) {
        // Find or create entry
        int idx = hash(key);
        int start = idx;
        
        while (table[idx].occupied) {
            if (table[idx].key == key) return table[idx].value;
            idx = (idx + 1) % capacity;
            if (idx == start) break;
        }
        
        // Key not found - insert new entry
        if (count >= capacity * 0.7) {
            resize();
            return (*this)[key]; // Recurse after resize
        }
        
        idx = hash(key);
        while (table[idx].occupied) idx = (idx + 1) % capacity;
        
        table[idx].key = key;
        table[idx].value = "";
        table[idx].occupied = true;
        count++;
        return table[idx].value;
    }
    
    const string& at(int key) const {
        int idx = hash(key);
        int start = idx;
        
        while (table[idx].occupied) {
            if (table[idx].key == key) return table[idx].value;
            idx = (idx + 1) % capacity;
            if (idx == start) break;
        }
        
        // Key not found - return empty string (shouldn't happen in normal use)
        static string empty = "";
        return empty;
    }
    
    bool contains(int key) const {
        int idx = hash(key);
        int start = idx;
        
        while (table[idx].occupied) {
            if (table[idx].key == key) return true;
            idx = (idx + 1) % capacity;
            if (idx == start) break;
        }
        return false;
    }
    
    int size() const { return count; }
    
    // Get all keys for simple loop iteration
    Vector<int> getKeys() const {
        Vector<int> keys;
        for (int i = 0; i < capacity; i++) {
            if (table[i].occupied) {
                keys.push_back(table[i].key);
            }
        }
        return keys;
    }
};

struct Route
{
    int to;
    int fuelCost;
    string departureTime;
    string arrivalTime;
    string departureDate;
    string shippingCompany;
    int totalCost;
    bool visible;
    Route() {
        to = 0;
        fuelCost = 0;
        departureTime = "";
        departureDate = "";
        arrivalTime = "";
        shippingCompany = "";
        visible = false;
        totalCost = 0;
    }
    Route(int a, int b, string c, string d, string e, string f, int cost = 0)
    {
        to = a;
        fuelCost = b;
        departureTime = c;
        departureDate = d;
        arrivalTime = e;
        shippingCompany = f;
        visible = false;
        totalCost = cost; 
    }
};

struct RouteLeg {
    string sourcePort;
    string destPort;
    string departureTime;
    string arrivalTime;
    string company;
    int cost;              // Fuel cost for this leg
    int layoverMinutes;    // Wait time before this leg (0 for first leg)
    int portCharge;        // Port charge if layover > 12 hours (0 otherwise)
    RouteLeg* next;

    RouteLeg(string s, string d, string dt, string at, string c, int co) {
        sourcePort = s;
        destPort = d;
        departureTime = dt;
        arrivalTime = at;
        company = c;
        cost = co;
        layoverMinutes = 0;
        portCharge = 0;
        next = nullptr;
    }
};

struct Preferences {
    string preferredCompany; // "" if none
    string avoidPort;        // "" if none
    int maxTime;             // -1 if none

    Preferences() {
        preferredCompany = "";
        avoidPort = "";
        maxTime = -1;
    }
};

// Forward declarations for time/layover functions (defined later)
int calculateLayover(string arrival, string departure);
int calculatePortChargeForLayover(string portName, int layoverMinutes);

class Graph
{
public:
    int V;
    Vector<Route> *adj; // ARRAY OF VECTORS

    Graph(int V)
    {
        this->V = V;
        adj = new Vector<Route>[V]; // easier to work with than list
    }

    void addEdge(int u, Route v)
    {
        adj[u].push_back(v);
    }
};

void filterRoutes(Graph* g, Preferences pref, HashMap& portMap) {
    for (int i = 0; i < g->V; i++) {
        for (int j = 0; j < g->adj[i].size(); j++) {
            Route& r = g->adj[i][j];
            r.visible = true; 
            if (pref.avoidPort != "") {
                // If destination is the avoided port
                if (portMap[r.to] == pref.avoidPort) {
                    r.visible = false;
                }
                // If source is the avoided port
                if (portMap[i] == pref.avoidPort) {
                    r.visible = false;
                }
            }
            if (pref.maxTime != -1 && r.fuelCost > pref.maxTime) {
                r.visible = false;
            }
        }
    }
}

RouteLeg* createRouteLinkedList(Vector<int>& path, Graph* g, const HashMap& portMap) {
    if (path.size() < 2) return nullptr;

    RouteLeg* head = nullptr;
    RouteLeg* tail = nullptr;
    string prevArrivalTime = "";
    string prevDestPort = "";

    for (int i = 0; i < path.size() - 1; i++) {
        int u = path[i];
        int v = path[i+1];
        
        // Find the route between u and v
        Route bestRoute;
        bool found = false;
        for (int k = 0; k < g->adj[u].size(); k++) {
            if (g->adj[u][k].to == v) {
                bestRoute = g->adj[u][k];
                found = true;
                break;
            }
        }

        if (found) {
            RouteLeg* newNode = new RouteLeg(portMap.at(u), portMap.at(v), 
                bestRoute.departureTime, bestRoute.arrivalTime, 
                bestRoute.shippingCompany, bestRoute.fuelCost);
            
            // Calculate layover from previous leg (if not first leg)
            if (i > 0 && prevArrivalTime != "") {
                newNode->layoverMinutes = calculateLayover(prevArrivalTime, bestRoute.departureTime);
                
                // Apply port charge if layover > 12 hours
                if (newNode->layoverMinutes > 12 * 60) {
                    newNode->portCharge = calculatePortChargeForLayover(prevDestPort, newNode->layoverMinutes);
                }
            }
            
            // Store for next iteration
            prevArrivalTime = bestRoute.arrivalTime;
            prevDestPort = portMap.at(v);
            
            if (head == nullptr) {
                head = tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
    }
    return head;
}

void displayRouteLinkedList(RouteLeg* head) {
    RouteLeg* temp = head;
    cout << "\n--- Journey Details ---\n";
    int totalCost = 0;
    
    while (temp != nullptr) {
        cout << temp->sourcePort << " -> " << temp->destPort << endl;
        cout << "   " << temp->departureTime << " - " << temp->arrivalTime;
        cout << " | Cost: $" << temp->cost << " | " << temp->company << endl;
        totalCost += temp->cost;
        temp = temp->next;
    }
    cout << "\nTotal Cost: $" << totalCost << endl;
    cout << "-----------------------\n";
}

// --- Time & Layover Logic ---

int timeToMinutes(string timeStr) {
    // Format: "HH:MM AM/PM" or "HH:MM" (assuming 24h for simplicity if AM/PM not present, but let's handle basic parsing)
    // Simplified parsing: assume "HH:MM" 24-hour format for easy calculation as per request
    // If input is "08:00 AM", we just take 8 and 0.
    
    int h = 0, m = 0;
    // Very basic parsing logic
    if (timeStr.length() >= 5) {
        h = stoi(timeStr.substr(0, 2));
        m = stoi(timeStr.substr(3, 2));
    }
    
    // Adjust for PM if needed (simple check)
    if (timeStr.find("PM") != string::npos && h != 12) {
        h += 12;
    }
    if (timeStr.find("AM") != string::npos && h == 12) {
        h = 0;
    }
    
    return h * 60 + m;
}

int calculateLayover(string arrival, string departure) {
    int arrMins = timeToMinutes(arrival);
    int depMins = timeToMinutes(departure);
    
    int diff = depMins - arrMins;
    if (diff < 0) {
        // Departure is next day
        diff += 24 * 60;
    }
    
    return diff;  // Return minutes for precise layover calculation
}

// Get port daily charge from PortCharges.txt by port name
int getPortChargeByName(string portName) {
    ifstream file("PortCharges.txt");
    string name;
    int charge;
    
    while (file >> name >> charge) {
        if (name == portName) {
            file.close();
            return charge;
        }
    }
    file.close();
    return 500;  // Default charge if port not found
}

// Calculate port charges if layover exceeds 12 hours
int calculatePortChargeForLayover(string portName, int layoverMinutes) {
    int layoverHours = layoverMinutes / 60;
    
    if (layoverHours > 12) {
        int dailyRate = getPortChargeByName(portName);
        // Charge full day rate for layovers exceeding 12 hours
        int days = (layoverHours + 23) / 24;  // Round up to next full day
        if (days < 1) days = 1;
        return dailyRate * days;
    }
    return 0;
}

int calculatePortCharges(int layoverHours, int dailyRate) {
    if (layoverHours > 12) {
        // Charge for a full day if > 12 hours
        return dailyRate;
    }
    return 0;
}

// --- Dynamic Route Updates ---

void insertStop(RouteLeg* head, string afterPort, RouteLeg* newLeg) {
    RouteLeg* temp = head;
    while (temp != nullptr) {
        if (temp->destPort == afterPort) {
            newLeg->next = temp->next;
            temp->next = newLeg;
            return;
        }
        temp = temp->next;
    }
    cout << "Port " << afterPort << " not found in route." << endl;
}

void removeStop(RouteLeg*& head, string portName) {
    if (head == nullptr) return;

    // If head is the one to remove (checking destPort as the stop)
    if (head->destPort == portName) {
        RouteLeg* toDelete = head;
        head = head->next;
        delete toDelete;
        return;
    }

    RouteLeg* temp = head;
    while (temp->next != nullptr) {
        if (temp->next->destPort == portName) {
            RouteLeg* toDelete = temp->next;
            temp->next = temp->next->next;
            delete toDelete;
            return;
        }
        temp = temp->next;
    }
    cout << "Port " << portName << " not found in route." << endl;
}

void dijkstra(Graph* g, int src, Vector<int>& dist, Vector<int>& parent, int mode = 0)
{
    int V = g->V;
    dist.setSize(V);
    parent.setSize(V);

    for (int i = 0; i < V; i++)
    {
        dist[i] = 1000000000;
        parent[i] = -1;
    }

    dist[src] = 0;

    Vector<bool> visited;
    visited.setSize(V);
    for (int i = 0; i < V; i++)
        visited[i] = false;

    for (int count = 0; count < V; count++)
    {
        int u = -1;
        for (int i = 0; i < V; i++)
        {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if (u == -1) break;

        visited[u] = true;

        for (int i = 0; i < g->adj[u].size(); i++)
        {
            Route r = g->adj[u][i];
            int v = r.to;
            int weight = (mode == 0) ? r.fuelCost : r.totalCost;

            if (!visited[v] && dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
        }
    }
}

void printPath(Vector<int>& parent, int dest, HashMap& portMap)
{
    // Terminal output disabled - paths shown graphically
    /*
    Vector<int> path;
    int crawl = dest;
    while (crawl != -1)
    {
        path.push_back(crawl);
        crawl = parent[crawl];
    }

    for (int i = path.size() - 1; i >= 0; i--)
    {
        cout << portMap[path[i]];
        if (i != 0)
            cout << " -> ";
    }
    cout << endl;
    */
}

Vector<Vector<int>> viewConnectingRoutes(Graph*g,string src,string des,HashMap portMap) {
    int max = 7;
    int from = -1, to = -1;
    Vector<int> keys = portMap.getKeys();
    for (int ki = 0; ki < keys.size(); ki++) {
        if (portMap[keys[ki]] == src)
            from = keys[ki];
        if (portMap[keys[ki]] == des)
            to = keys[ki];
    }
    Vector<Vector<int>> paths;
    if (from == -1 || to == -1) {
        cout << "Invalid port name passed in the function viewConnectingRoutes" << endl;
        return paths;
    }
    Queue<Vector<int>>q;
    Vector<int> temp;
    temp.push_back(from);
    q.push(temp); // will always start from the source
    while (!q.empty()) {
        Vector<int> path = q.front();
        q.pop();
        if (path.back() == to) {
                paths.push_back(path);
        }
        for (auto& next : g->adj[path.back()]) { 
            bool visited = false;
            for (int node : path) {
                if (node == next.to) {
                    visited = true;
                    break;
                }
            }
            if (!visited) {
                Vector<int> newPath = path;
                newPath.push_back(next.to); 
                if (newPath.size() > max)
                    continue;
                q.push(newPath);            
            }
        }
     }
    return paths;
}

// Filtered version that respects preferences (avoidPort and preferredCompany)
Vector<Vector<int>> viewConnectingRoutesFiltered(Graph* g, string src, string des, HashMap portMap, Preferences pref) {
    int max = 7;
    int from = -1, to = -1;
    int avoidPortID = -1;
    
    Vector<int> keys = portMap.getKeys();
    for (int ki = 0; ki < keys.size(); ki++) {
        if (portMap[keys[ki]] == src)
            from = keys[ki];
        if (portMap[keys[ki]] == des)
            to = keys[ki];
        if (pref.avoidPort != "" && portMap[keys[ki]] == pref.avoidPort)
            avoidPortID = keys[ki];
    }
    
    Vector<Vector<int>> paths;
    Vector<Vector<int>> preferredPaths;
    
    if (from == -1 || to == -1) {
        return paths;
    }
    
    Queue<Vector<int>> q;
    Vector<int> temp;
    temp.push_back(from);
    q.push(temp);
    
    while (!q.empty()) {
        Vector<int> path = q.front();
        q.pop();
        
        if (path.back() == to) {
            // Check if path contains avoided port
            bool containsAvoidedPort = false;
            if (avoidPortID != -1) {
                for (int i = 1; i < path.size() - 1; i++) { // Skip src and dest
                    if (path[i] == avoidPortID) {
                        containsAvoidedPort = true;
                        break;
                    }
                }
            }
            
            if (!containsAvoidedPort) {
                // Check if path uses preferred company on all legs
                bool usesPreferredCompany = true;
                if (pref.preferredCompany != "") {
                    for (int i = 0; i < path.size() - 1; i++) {
                        int u = path[i];
                        int v = path[i + 1];
                        bool foundPreferred = false;
                        for (auto& route : g->adj[u]) {
                            if (route.to == v && route.shippingCompany == pref.preferredCompany) {
                                foundPreferred = true;
                                break;
                            }
                        }
                        if (!foundPreferred) {
                            usesPreferredCompany = false;
                            break;
                        }
                    }
                }
                
                if (usesPreferredCompany && pref.preferredCompany != "") {
                    preferredPaths.push_back(path);
                }
                paths.push_back(path);
            }
        }
        
        for (auto& next : g->adj[path.back()]) {
            // Skip if going to avoided port (unless it's the final destination)
            if (avoidPortID != -1 && next.to == avoidPortID && next.to != to) {
                continue;
            }
            
            bool visited = false;
            for (int node : path) {
                if (node == next.to) {
                    visited = true;
                    break;
                }
            }
            if (!visited) {
                Vector<int> newPath = path;
                newPath.push_back(next.to);
                if (newPath.size() > max)
                    continue;
                q.push(newPath);
            }
        }
    }
    
    // If preferred company paths exist, return only those
    if (preferredPaths.size() > 0) {
        return preferredPaths;
    }
    // Otherwise return all valid paths (without avoided ports)
    return paths;
}
Vector<Vector<int>> bookRoutes(Graph*g, HashMap portmap, int autoChoice = 0){
    string from, to, date;
    
    // Separate validation for source port - keep asking until valid
    bool fromExists = false;
    while (!fromExists) {
        cout << "Enter the source port: ";
        cin >> from;
        Vector<int> keys = portmap.getKeys();
        for(int ki = 0; ki < keys.size(); ki++) {
            if(portmap[keys[ki]] == from) {
                fromExists = true;
                break;
            }
        }
        if(!fromExists) {
            cout << "Invalid Source Port. Please try again." << endl;
        }
    }

    // Separate validation for destination port - keep asking until valid
    bool toExists = false;
    while (!toExists) {
        cout << "Enter the destination port: ";
        cin >> to;
        Vector<int> keys = portmap.getKeys();
        for(int ki = 0; ki < keys.size(); ki++) {
            if(portmap[keys[ki]] == to) {
                toExists = true;
                break;
            }
        }
        if(!toExists) {
            cout << "Invalid Destination Port. Please try again." << endl;
        }
    }

    cout << "Enter the voyage date: ";
    cin >> date;

    int choice;
    if (autoChoice != 0) {
        choice = autoChoice;
    } else {
        cout << "\nSelect an option:\n";
        cout << "1. View All Routes\n";
        cout << "2. Find Shortest Route (Time-Based)\n";
        cout << "3. Find Cheapest Route (Cost-Based)\n";
        cout << "4. Apply Ship Preferences\n";
        cout << "Enter your choice: ";
        cin >> choice;
    }

    Preferences pref;
    bool preferencesApplied = false;
    
    if (choice == 4) {
        cout << "Enter preferred company (or 'none'): ";
        string comp; cin >> comp;
        if (comp != "none") pref.preferredCompany = comp;
        
        cout << "Enter port to avoid (or 'none'): ";
        string avoid; cin >> avoid;
        if (avoid != "none") pref.avoidPort = avoid;
        
        cout << "Enter max cost/time (or -1): ";
        int maxT; cin >> maxT;
        pref.maxTime = maxT;
        
        preferencesApplied = true;
        filterRoutes(g, pref, portmap);
        cout << "Preferences applied. Now select: \n";
        cout << "1. View All Routes\n";
        cin >> choice;
    }

    Vector<Vector<int>> resultPaths;

    if (choice == 1) {
        // Use filtered version if preferences were applied
        if (preferencesApplied) {
            resultPaths = viewConnectingRoutesFiltered(g, from, to, portmap, pref);
        } else {
            resultPaths = viewConnectingRoutes(g, from, to, portmap);
        }
        for (int i = 0; i < resultPaths.size(); i++) {
            // Path is displayed graphically, not on terminal
            RouteLeg* head = createRouteLinkedList(resultPaths[i], g, portmap);
            // displayRouteLinkedList(head);  // Disabled terminal output
        }
    }
    else {
        cout << "Invalid choice." << endl;
    }

    return resultPaths;
}

struct Ship {
    int shipID;
    string shipName;
    string companyName;
    string arrivalTime;      // format: "HH:MM"
    string departureTime;    // format: "HH:MM"
    int baseCost;
    int extraCost;
    bool hasLeft;

    // Default constructor
    Ship() {
        shipID = 0;
        shipName = "";
        companyName = "";
        arrivalTime = "00:00";
        departureTime = "00:00";
        baseCost = 0;
        extraCost = 0;
        hasLeft = false;
    }

    // Constructor with values
    Ship(int id, string name, string company, string arrive, string depart, int cost) {
        shipID = id;
        shipName = name;
        companyName = company;
        arrivalTime = arrive;
        departureTime = depart;
        baseCost = cost;
        extraCost = 0;
        hasLeft = false;
    }
};

class PortDock {
public:
    string portName;
    int portID;
    int costPerHour;    // extra cost per hour if ship is late

    // 5 queues for 5 shipping companies
    Queue<Ship> companyQueues[5];
    string companyNames[5];

    PortDock() {
        portName = "";
        portID = 0;
        costPerHour = 100;
        companyNames[0] = "Evergreen";
        companyNames[1] = "Maersk";
        companyNames[2] = "MSC";
        companyNames[3] = "CMA";
        companyNames[4] = "Hapag";
    }

    PortDock(string name, int id, int hourlyRate) {
        portName = name;
        portID = id;
        costPerHour = hourlyRate;
        companyNames[0] = "Evergreen";
        companyNames[1] = "Maersk";
        companyNames[2] = "MSC";
        companyNames[3] = "CMA";
        companyNames[4] = "Hapag";
    }

    // Find queue number for a company
    int getQueueIndex(string company) {
        for (int i = 0; i < 5; i++) {
            if (companyNames[i] == company) {
                return i;
            }
        }
        return -1;
    }

    // Add ship to correct queue
    void addShipToQueue(Ship ship) {
        int queueNum = getQueueIndex(ship.companyName);
        if (queueNum != -1) {
            companyQueues[queueNum].push(ship);
            cout << "Ship " << ship.shipName << " added to " << ship.companyName << " queue at " << portName << endl;
            cout << "Arrival: " << ship.arrivalTime << ", Departure: " << ship.departureTime << endl;
        }
        else {
            cout << "Error: Company " << ship.companyName << " not found!" << endl;
        }
    }

    // Remove ship from queue when it leaves
    Ship removeShipFromQueue(string company) {
        int queueNum = getQueueIndex(company);
        Ship ship;
        if (queueNum != -1 && !companyQueues[queueNum].empty()) {
            ship = companyQueues[queueNum].front();
            companyQueues[queueNum].pop();
            ship.hasLeft = true;
            cout << "Ship " << ship.shipName << " departed from " << portName << endl;
        }
        else {
            cout << "No ships in " << company << " queue" << endl;
        }
        return ship;
    }

    // Look at first ship without removing
    Ship peekShip(string company) {
        int queueNum = getQueueIndex(company);
        Ship ship;
        if (queueNum != -1 && !companyQueues[queueNum].empty()) {
            ship = companyQueues[queueNum].front();
        }
        return ship;
    }

    // Display all queues
    void displayAllQueues() {
        cout << "\n===== Queues at " << portName << " =====" << endl;
        for (int i = 0; i < 5; i++) {
            cout << companyNames[i] << " Queue: ";
            if (companyQueues[i].empty()) {
                cout << "Empty";
            }
            else {
                Queue<Ship> temp = companyQueues[i];
                int idx = temp.frontIdx;
                int c = temp.count;
                while (c > 0) {
                    Ship s = temp.arr[idx];
                    cout << s.shipName << " ";
                    idx = (idx + 1) % temp.size;
                    c--;
                }
            }
            cout << endl;
        }
        cout << "================================\n" << endl;
    }
};

// Convert time string "HH:MM" to total minutes
int convertTimeToMinutes(string timeStr) {
    int hours = 0;
    int minutes = 0;

    // Simple parsing: take first 2 chars as hours, chars 3-4 as minutes
    if (timeStr.length() >= 5) {
        hours = stoi(timeStr.substr(0, 2));
        minutes = stoi(timeStr.substr(3, 2));
    }

    // Handle AM/PM if present
    // Handle AM/PM if present (Manual check without string::npos)
    bool isPM = false;
    bool isAM = false;
    for (int i = 0; i < timeStr.length(); i++) {
        if (timeStr[i] == 'P') isPM = true;
        if (timeStr[i] == 'A') isAM = true;
    }

    if (isPM && hours != 12) {
        hours = hours + 12;
    }
    if (isAM && hours == 12) {
        hours = 0;
    }

    return (hours * 60) + minutes;
}

// Convert minutes back to time string "HH:MM"
string convertMinutesToTime(int totalMinutes) {
    int hours = (totalMinutes / 60) % 24;
    int minutes = totalMinutes % 60;

    string timeStr = "";

    // Add leading zero for hours
    if (hours < 10) {
        timeStr = "0";
    }
    timeStr = timeStr + to_string(hours) + ":";

    // Add leading zero for minutes
    if (minutes < 10) {
        timeStr = timeStr + "0";
    }
    timeStr = timeStr + to_string(minutes);

    return timeStr;
}

// Calculate how many minutes late a ship is
int calculateLateMinutes(string scheduledDeparture, string actualDeparture) {
    int scheduledMins = convertTimeToMinutes(scheduledDeparture);
    int actualMins = convertTimeToMinutes(actualDeparture);

    int lateMins = actualMins - scheduledMins;

    // If negative, ship left early or on time
    if (lateMins < 0) {
        // Handle case where actual is next day (e.g., scheduled 23:00, actual 01:00)
        lateMins = lateMins + (24 * 60);
    }

    return lateMins;
}

// Calculate extra cost based on how late the ship is
int calculateExtraCost(string scheduledDeparture, string actualDeparture, int costPerHour) {
    int lateMinutes = calculateLateMinutes(scheduledDeparture, actualDeparture);

    // If ship left on time or early, no extra cost
    if (lateMinutes <= 0) {
        return 0;
    }

    // Calculate hours (round up - charge full hour for any partial hour)
    int lateHours = lateMinutes / 60;
    if (lateMinutes % 60 > 0) {
        lateHours = lateHours + 1;
    }

    int extraCost = lateHours * costPerHour;

    cout << "Ship is " << lateMinutes << " minutes late (" << lateHours << " hours)" << endl;
    cout << "Extra cost: $" << extraCost << endl;

    return extraCost;
}

// Process ship departure - calculate total cost including penalties
int processShipDeparture(PortDock& port, string company, string actualDepartureTime) {
    Ship ship = port.peekShip(company);

    if (ship.shipID == 0 && ship.shipName == "") {
        cout << "No ship to process!" << endl;
        return 0;
    }

    cout << "\n--- Processing Departure ---" << endl;
    cout << "Ship: " << ship.shipName << endl;
    cout << "Scheduled Departure: " << ship.departureTime << endl;
    cout << "Actual Departure: " << actualDepartureTime << endl;

    // Calculate extra cost if late
    int extraCost = calculateExtraCost(ship.departureTime, actualDepartureTime, port.costPerHour);

    int totalCost = ship.baseCost + extraCost;

    cout << "Base Cost: $" << ship.baseCost << endl;
    cout << "Extra Cost: $" << extraCost << endl;
    cout << "TOTAL COST: $" << totalCost << endl;
    cout << "-----------------------------\n" << endl;

    // Remove ship from queue
    port.removeShipFromQueue(company);

    return totalCost;
}

// Simple function to check if a ship will be late
bool willShipBeLate(string scheduledDeparture, string currentTime) {
    int scheduledMins = convertTimeToMinutes(scheduledDeparture);
    int currentMins = convertTimeToMinutes(currentTime);

    if (currentMins > scheduledMins) {
        cout << "WARNING: Ship is running late!" << endl;
        return true;
    }
    return false;
}

// Get total time ship has been docked (in minutes)
int getDockedTime(string arrivalTime, string currentTime) {
    int arrivalMins = convertTimeToMinutes(arrivalTime);
    int currentMins = convertTimeToMinutes(currentTime);

    int dockedMins = currentMins - arrivalMins;

    // Handle overnight docking
    if (dockedMins < 0) {
        dockedMins = dockedMins + (24 * 60);
    }

    return dockedMins;
}

// Display ship status with time info
void displayShipStatus(Ship ship, string currentTime) {
    cout << "\n=== Ship Status ===" << endl;
    cout << "Ship Name: " << ship.shipName << endl;
    cout << "Company: " << ship.companyName << endl;
    cout << "Arrival Time: " << ship.arrivalTime << endl;
    cout << "Scheduled Departure: " << ship.departureTime << endl;
    cout << "Current Time: " << currentTime << endl;

    int dockedMins = getDockedTime(ship.arrivalTime, currentTime);
    cout << "Time Docked: " << (dockedMins / 60) << " hours " << (dockedMins % 60) << " minutes" << endl;

    if (willShipBeLate(ship.departureTime, currentTime)) {
        int lateMins = calculateLateMinutes(ship.departureTime, currentTime);
        cout << "Status: LATE by " << lateMins << " minutes" << endl;
    }
    else {
        cout << "Status: On Schedule" << endl;
    }
    cout << "==================\n" << endl;
}
