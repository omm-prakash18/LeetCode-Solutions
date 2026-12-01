/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    Node* clone(Node* node,unordered_map<Node* ,Node* > &np)
    {
        Node* newNode =new Node(node->val);
        np[node]=newNode;
        for(auto n:node->neighbors)
        {
            if(np.find(n) == np.end())
            {
                (newNode->neighbors).push_back(clone(n,np));
            }
            else{
                (newNode->neighbors).push_back(np[n]);
            }
        }
        return newNode;
    }
    Node* cloneGraph(Node* node) {
        if(!node)
        {
            return nullptr;
        }
        
        unordered_map<Node* ,Node* > np;
        return clone(node,np);
    }
};