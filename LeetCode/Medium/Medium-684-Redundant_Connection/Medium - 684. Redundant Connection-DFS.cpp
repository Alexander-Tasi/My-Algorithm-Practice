class Solution{
public:
    // Helper function for DFS to check if there is an existing path from current to target
    bool dfs(int curr, int target, vector<vector<int>>& adj, vector<bool>& visited){
        // If the current node is target, a path exist
        if(curr == target){
            return true;
        }
        // Mark the current node as visited to prevent infinite loops(cycle)
        visited[curr] = true;

        // Explore all adjacent neighbors
        for(int neighbor : adj[curr]){
            // Only visit unvisited neighbors(avoid infinite loop)
            if(!visited[neighbor]){
                // If any branch reach target
                if(dfs(neighbor, target, adj, visited)){
                    return true;
                }
            }
        }
        // Target not found in any adjacent branch
        return false;
    }

    vector<int> findRedundantEdge(vector<vector<int>>& edges){
        int n = edges.size();
        // Adjacent list (1-based indexing)
        vector<vector<int>> adj(n+1);

        // Process edge (Check and Build strategy)
        for(auto& edge : edges){
            int u = edge[0];
            int v = edge[1];

            // Reset visited array before each DFS traversal
            vector<bool> visited(n+1, false);

            // Run DFS if both u and v are already present in the graph
            if(!adj[u].empty() && !adj[v].empty(){

                // If a path already exists between u and v BEFORE adding this edge,
                // adding this edge will definitely create a cycle
                if(dfs(u, v, adj, visited)){
                    return edge;
                }
            }
            // Otherwise, it's safe to add the edge to the graph
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        return {};
    }
};
