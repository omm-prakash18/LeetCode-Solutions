struct Node {
    int val; Node *left, *right, *next;
    Node(int x = 0, Node *l = nullptr, Node *r = nullptr, Node *n = nullptr) : val(x), left(l), right(r), next(n) {}
};
