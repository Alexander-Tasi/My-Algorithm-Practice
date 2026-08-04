class Solution{
public:
    vector<int> parent;

    // Helper function to find the root of a node with Path Compression
    int find(int i){
        if(parent[i] == i){
            return i;
        }
        // Path Compression: dynamically update the parent to the root
        return parent[i] = find(parent[i]);
    }

    vector<int> findRedundantEdge(vector<vector<int>>& edges){
        int n = edges.size();
        // 1-based indexing as node are labeled from1 to N
        parent.resize(n+1);

        // Initailly, each node is its own parent
        for(int i = 1; i <= n; i++){
            parent[i] = i;
        }

        // Process each edge
        for(auto& edge : edges){
            int u = edge[0];
            int v = edge[1];

            int rootU = find(u);
            int rootV = find(v);

            // If they share the same root, adding this edge creates a cycle
            if(rootU == rootV){
                return edge;
            }
            //Otherwise, union the two components
            parent(rootV) = rootU;
        }
        // a default return value
        return {};
    }
};