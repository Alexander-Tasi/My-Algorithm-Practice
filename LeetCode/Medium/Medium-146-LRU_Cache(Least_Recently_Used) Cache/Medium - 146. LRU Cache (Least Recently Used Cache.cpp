#include <unordered_map>

using namespace std;

// Dafine a doubly linked list node
struct Node{
    int key;
    int value;
    Node* prev;
    Node* next;

    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr){}
};

class LRUCache{
private:
    int capacity;
    // Hash map: store key and node pointer for O(1) lookup
    unordered_map<int, Node*> cache;
    Node* dummy_head;// Dummy head node (always points to the most recently used node)
    Node* dummy_tail;// Dummy tail node (always points to the least recently used node)

    // Helper function: insert a node right after the dummy_head 
    void addNode(Node* node){
        node->prev = dummy_head;
        node->next = dummy_head->next;
        dummy_head->next->prev = node;
        dummy_head->next = node;
    }

    // Helper function: disconnect and remove a node from its position
    void removeNode(Node* node){
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Helper function: move a node to the head
    void moveToHead(Node* node){
        removeNode(node);
        addNode(node);
    }

    // Helper function: pop and return the least recently used node
    Node* popTail(){
        Node* res = dummy_tail->prev;
        removeNode(res);
        return res;
    }

public:
    LRUCache(int capacity){
        this->capacity = capacity;
        // Initialize dummy head and tail nodes to avoid null pointer checks during insertions/deletions
        dummy_head = new Node(-1, -1);
        dummy_tail = new Node(-1. -1);
        dummy_head->next = dummy_tail;
        dummy_tail->prev = dummy_head;
    }

    int get(int key){
        // Cache miss: Key not found in the hash map
        if(cache.find(key) == cache.end()){
            return -1;
        }

        // Cache hit: Retrieve the node and move it to the head
        Node* node = cache[key];
        moveToHead(node);
        return node->value;
    }

    void put(int key, int value){
        if(cache.find(key) != cache.end()){
            // Key already exists: update the value and move the node to the head
            Node* node = cache[key];
            node->value = value;
            moveToHead(node);
        }else{
            // Key does not exist: create a new node and insert it at the head
            Node* new_node = Node(key, value);
            cache[key] = new_node;
            addNode(new_node);

            // If capacity is exceeded, evict the least recently used node (tail)
            if(cache.size() > capacity){
                Node* tail = popTail();
                // CRITICAL TRAP AVOIDANCE: Remove the key from the hash map before deleting the node
                cache.erase(tail->key);
                delete tail;
            }
        }
    }

    ~LRUCache(){
        Node* curr = dummy_head;
        while(curr != nullptr){
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }
};