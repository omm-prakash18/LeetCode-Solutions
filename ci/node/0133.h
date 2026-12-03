struct Node {
    int val; vector<Node*> neighbors;
    Node(int x = 0, vector<Node*> n = {}) : val(x), neighbors(n) {}
};
