#include<vector>
#include<string>

using namespace std;

class TrieNode{
public:
    // store the complete word at the leaf node to save string concatenation time
    string word = "";
    TrieNode* children[26] = {nullptr};
};

class Solution{
    TrieNode* root;
    vector<string> results;
    // size of the board
    int rows, cols;
    // four directions for DFS traversal
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    // helper function to build the trie
    void insert(string& word){
        TrieNode* node = root;
        for(char c : word){
            int index = c - 'a';
            if(!node->children[index]){
                node->children[index] = new TrieNode();
            }
            node = node->children[index];
        }
        // mark the end of the word and store the full string
        node->word = word;
    }

    // backtracking function to search word in the grid
    void dfs(vector<vector<char>>& board, int r, int c, TrieNode* node){

        char ch = board[r][c];

        // return if the cell is already visited('#'), or the path doesn't in Trie
        if(ch == '#' || node->children[ch - 'a'] == nullptr) return;

        TrieNode* nextNode = node->children[ch - 'a'];

        // if a valid word is found
        if(nextNode->word != ""){
            results.push_back(nextNode->word);
            // Clear the word to prevent adding the same word multiple times
            nextNode->word = "";
        }

        // mark the current cell as visited (start backtracking)
        board[r][c] = '#'; 

        // Explore 4 adjacent directions
        for (auto& dir : dirs) {
            int nr = r + dir[0], nc = c + dir[1];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                dfs(board, nr, nc, nextNode);
            }
        }

        // Restore cell's character (End backtracking)
        board[r][c] = ch; 
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        // Step 1: Build the Trie with the given words
        root = new TrieNode();
        for (const string& word : words) {
            insert(word);
        }

        rows = board.size();
        cols = board[0].size();

        // Step 2: Traverse the grid and start DFS from each cell
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                dfs(board, r, c, root);
            }
        }

        return results;
    }
};
