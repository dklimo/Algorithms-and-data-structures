#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream> 

using namespace std;

class Tree {
private:
    struct Node {
        int key;
        Node* L;
        Node* R;
        int height;
        int depth;
        Node(int k) : key(k), L(nullptr), R(nullptr), height(0), depth(0) {}
    };

    Node* root;

    Node* insert(Node* v, int key) {
        if (!v) {
            return new Node(key);
        }
        if (key < v->key) {
            v->L = insert(v->L, key);
        }
        else if (key > v->key) {
            v->R = insert(v->R, key);
        }
        return v;
    }

    int height(Node* v) {
        if (!v)
            return -1;
        v->height = max(height(v->L), height(v->R)) + 1;
        return v->height;
    }

    void Depth(Node* v, int depth) {
        if (!v)
            return;

        v->depth = depth;
        Depth(v->L, depth + 1);
        Depth(v->R, depth + 1);
    }

    void collect(Node* v, int lvl, vector<Node*>& samelvl) {
        if (!v) return;
        if (root->height - v->depth == lvl) {
            samelvl.push_back(v);
        }
        collect(v->L, lvl, samelvl);
        collect(v->R, lvl, samelvl);
    }

    Node* findMin(Node* v) {
        while (v->L) {
            v = v->L;
        }
        return v;
    }

    Node* remove(Node* v, int x) {
        if (!v) {
            return nullptr;
        }
        if (x < v->key) {
            v->L = remove(v->L, x);
            return v;
        }
        else if (x > v->key) {
            v->R = remove(v->R, x);
            return v;
        }
        else {
            if (!v->L) {
                Node* r = v->R;
                delete v;
                return r;
            }
            else if (!v->R) {
                Node* l = v->L;
                delete v;
                return l;
            }
            else {
                Node* minNode = findMin(v->R);
                v->key = minNode->key;
                v->R = remove(v->R, minNode->key);
            }
            return v;
        }
    }

    void preorder(Node* v, ofstream& out) {
        if (!v)
            return;

        out << v->key << endl;

        preorder(v->L, out);
        preorder(v->R, out);
    }

    void clear(Node* v) {
        if (!v) return;
        clear(v->L);
        clear(v->R);
        delete v;
    }

public:
    Tree() : root(nullptr) {}
    ~Tree() {
        clear(root);
    }

    void insert(int key) {
        root = insert(root, key);
    }

    void remove(int key) {
        root = remove(root, key);
    }

    void process() {
        if (!root)
            return;
        height(root);
        Depth(root, 0);

        int lvl = root->height / 2;
        vector<Node*> allNodes;
        collect(root, lvl, allNodes);
        vector<Node*> balanced;
        for (auto* v : allNodes) {
            int hl = (v->L ? v->L->height : -1);
            int hr = (v->R ? v->R->height : -1);
            if (hl == hr) {
                balanced.push_back(v);
            }
        }

        if (balanced.size() % 2 == 1) {
            int m = balanced[balanced.size() / 2]->key;
            remove(m);
        }
    }

    void preorderToFile(ofstream& out) {
        preorder(root, out);
    }
};

int main() {
    ifstream in("in.txt");
    ofstream out("out.txt");
    int x;
    Tree tree;
    while (in >> x) {
        tree.insert(x);
    }
    tree.process();
    tree.preorderToFile(out);

    return 0;
}