#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

int findShortestPath(int N, const vector<vector<int>>& adj) {
    vector<int> distance(N + 1, INT_MAX);
    queue<int> q;
    
    distance[1] = 0;
    q.push(1);
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        for (int neighbor : adj[current]) {
            if (distance[neighbor] == INT_MAX) {
                distance[neighbor] = distance[current] + 1;
                q.push(neighbor);
            }
        }
    }
    
    return distance[N];
}

int main() {
    int t, n, m;
    cin >> t;
    
    while (t--) {
        cin >> n >> m;
        
        vector<vector<int>> adj(n + 1);
        
        for (int i = 0; i < m; ++i) {
            int x, y;
            cin >> x >> y;
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
        
        int shortest_path_length = findShortestPath(n, adj);
        
        if (shortest_path_length == INT_MAX) {
            cout << -1 << endl; 
        } else {
            cout << shortest_path_length << endl;
        }
        
        for (auto& neighbors : adj) {
            neighbors.clear();
        }
        adj.clear();
    }
    
    return 0;
}
