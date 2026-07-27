
class TrieNode{
public:
    bool isEnd;
    TrieNode* children[26];

    TrieNode(){
        isEnd = false;
        for(int i = 0; i < 26; i++){
            children[i] = nullptr;
        }
    }
};

class Trie{
private:
    TrieNode* root;

public:

    Trie(){
        root = new TrieNode();
    }

    void insert(string word){

        TrieNode* node = root;

        int index;
        for(char c : word){
            index = c - 'a';
            if(node->children[index] == nullptr){
                node->children[index] = new TrieNode();
            }
            node = node->children[index];
        }
        node->isEnd = true;
    }

    void search(string word){

        TrieNode* node = root;

        int index;
        for(char c : word){
            index = c - 'a';
            if(node->children[index] == nullptr){
                return false;
            }
            node = node->children[index];
        }
        return node->isEnd;
    }

     void startWith(string prefix){

        TrieNode* node = root;

        int index;
        for(char c : prefix){
            index = c - 'a';
            if(node->children[index] == nullptr){
                return false;
            }
            node = node->children[index];
        }
        return true;
    }
};
