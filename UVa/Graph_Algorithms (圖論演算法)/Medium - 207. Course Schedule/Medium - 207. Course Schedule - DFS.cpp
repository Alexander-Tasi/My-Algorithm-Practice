#include<vector>

class Solution{
public:
    bool canFinish(int numCourse, vector<vector<int>>& prerequisities){
        vector<vector<int>> adj(numCourse);
        // State array: 0 = unvisited, 1 = visiting(on the current path)
        // 2 = visited(safe)
        vector<int> state(numCourse, 0);

        // Build adjacency list (prerequisite -> course)
        for(const auto& pre : prerequisities){
            adj[pre[1]].push_back(pre[0]);
        }

        // Check every node (to handle disconnected components)
        for(int i = 0; i < numCourse; i++){
            if(state[i] == 0){// if thr node is unvisited
                if(hasCycle(i, adj, state)){
                    return false;// Cycle detected, fail to finish all courses
                }
            }
        }
        return true;
    }

private:
    bool hasCycle(int node, const vector<vector<int>>& adj, vector<int>& state){
        // Mark as visiting (currently exploring this path)
        state[node] = 1;

        for(int nextNode : adj[node]){
            if(state[nextNode] == 1){

                // Encounter a node currently on the same path -> Cycle detected
                return true;
            }else if(state[nextNode] == 0){

                // Continue DFS exploration
                if(hasCycle(nextNode, adj, state)){
                    return true;
                }
            }
            // If state is 2, it's already verified as safe, skip it
        }
        // All subsequent paths explored without cycles, mark as safe
        state[node] = 2;
        return false;
    }
};
