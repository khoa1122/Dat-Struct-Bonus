

#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

class Result {
public:
    int length;
    int weight;
    int* path;
};

// Please omplete the graph class.
// Remember this is an undirected graph
// of "size" nodes labeled from 0 to size-1.
class Graph {

private:

    // this variable holds the matrix
    int** m;

    // this variable holds the number of nodes in graph
    int size;

public:

    int Degree(int i);
    void Add(int i, int j, int w);
    int IsEdge(int i, int j);
    int IsPath(int i, int j);
    int* DFT(int i);
    int* BFT(int i);

    Result* Dijkstra(int i, int j);


    // this is the constructor with input arguments
    // remember to allocate space for matrix "m" and
    // initialize all entries to zero
    //
    // Initialization is important because in "main"
    // we only add edges to the matrix and assume its
    // rest entries are zeros.
    Graph(int n);
};

Graph::Graph(int n) {
    size = n;
    m = new int*[size];
    for (int i = 0; i < size; ++i) {
        m[i] = new int[size];
        for (int j = 0; j < size; ++j) {
            m[i][j] = 0;
        }
    }
}

void Graph::Add(int i, int j, int w) {
    if (i >= 0 && i < size && j >= 0 && j < size) {
        m[i][j] = w;
        m[j][i] = w;
    }
}

int Graph::Degree(int i) {
    if (i < 0 || i >= size) return 0;
    int deg = 0;
    for (int j = 0; j < size; ++j) {
        if (m[i][j] != 0) deg++;
    }
    return deg;
}

int Graph::IsEdge(int i, int j) {
    if (i >= 0 && i < size && j >= 0 && j < size && m[i][j] != 0) return 1;
    return 0;
}

int Graph::IsPath(int i, int j) {
    if (i == j) return 1;

    // BFS to check path existence
    bool* visited = new bool[size];
    for(int k=0; k<size; k++) visited[k] = false;

    std::queue<int> q;
    q.push(i);
    visited[i] = true;

    bool found = false;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        if (u == j) {
            found = true;
            break;
        }

        for(int neighbor=0; neighbor<size; neighbor++){
            if(m[u][neighbor] != 0 && !visited[neighbor]){
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    delete[] visited;
    return found ? 1 : 0;
}

int* Graph::DFT(int i) {
    int* result = new int[size];
    bool* visited = new bool[size];
    for (int k = 0; k < size; k++) visited[k] = false;

    int count = 0;
    vector<int> s;
    s.push_back(i);

    while (!s.empty()) {
        int u = s.back();
        s.pop_back();

        if (!visited[u]) {
            visited[u] = true;
            result[count++] = u;

            // To visit smaller neighbors first in a DFS using a stack,
            // we must push them in reverse order (largest first).
            for (int v = size - 1; v >= 0; v--) {
                if (m[u][v] != 0 && !visited[v]) {
                    s.push_back(v);
                }
            }
        }
    }
    delete[] visited;
    return result;
}

int* Graph::BFT(int i) {
    int* result = new int[size];
    bool* visited = new bool[size];
    for (int k = 0; k < size; k++) visited[k] = false;

    int count = 0;
    queue<int> q;
    q.push(i);
    visited[i] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result[count++] = u;

        for (int v = 0; v < size; v++) {
            if (m[u][v] != 0 && !visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    delete[] visited;
    return result;
}

Result* Graph::Dijkstra(int i, int j) {
    Result* res = new Result();

    int* dist = new int[size];
    int* parent = new int[size];
    bool* visited = new bool[size];

    for(int k=0; k<size; k++){
        dist[k] = INT_MAX;
        parent[k] = -1;
        visited[k] = false;
    }

    dist[i] = 0;

    for(int count = 0; count < size; count++){
        int u = -1;
        int minVal = INT_MAX;

        // Find unvisited node with smallest distance
        for(int k=0; k<size; k++){
            if(!visited[k] && dist[k] < minVal){
                minVal = dist[k];
                u = k;
            }
        }

        if(u == -1) break; // No reachable nodes left
        visited[u] = true;

        if(u == j) break; // Target reached

        for(int v=0; v<size; v++){
            if(m[u][v] != 0 && !visited[v]){
                // Relaxation step
                if(dist[u] != INT_MAX && dist[u] + m[u][v] < dist[v]){
                    dist[v] = dist[u] + m[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    // Reconstruct path
    if(dist[j] == INT_MAX){
        res->length = 0;
        res->weight = 0;
        res->path = nullptr;
    } else {
        res->weight = dist[j];
        vector<int> pathVec;
        int curr = j;
        while(curr != -1){
            pathVec.push_back(curr);
            curr = parent[curr];
        }

        res->length = pathVec.size();
        res->path = new int[res->length];
        // Reverse path
        for(int k=0; k<res->length; k++){
            res->path[k] = pathVec[res->length - 1 - k];
        }
    }

    delete[] dist;
    delete[] parent;
    delete[] visited;

    return res;
}


int main()
{

    int mode, size, i, j, w;

    int a, b; // node numbers used for testing

    cin >> mode >> size >> a >> b;

    Graph x(size);

    while (cin >> i >> j >> w) {
        x.Add(i, j, w);
    }

    // Mode 0: test IsEdge()
    if (mode == 0) {
        cout << x.IsEdge(a, b);
    }
    // Mode 1: test IsPath()
    else if (mode == 1) {
        cout << x.IsPath(a, b);
    }
    // Mode 2: test Degree()
    else if (mode == 2) {
        cout << x.Degree(a);
    }
    // Mode 3: test DFT()
    else if (mode == 3) {
        int* s = x.DFT(a);
        for (int i = 0; i < size; i++) {
            cout << s[i];
        }
    }
    // Mode 4: test BFT()
    else if (mode == 4) {
        int* s = x.BFT(a);
        for (int i = 0; i < size; i++) {
            cout << s[i];
        }
    }
    // Mode 5: test Dijkstra()
    else if (mode == 5) {
        Result *z = x.Dijkstra(a, b);
        cout << z->length << endl;
        cout << z->weight << endl;
        for (int i = 0; i < z->length; i++) {
            cout << z->path[i];
        }
    }

    return 0;

}