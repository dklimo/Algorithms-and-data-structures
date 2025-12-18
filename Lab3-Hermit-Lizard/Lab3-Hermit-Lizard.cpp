#include <iostream>
#include <vector>
using namespace std;
void build(int left, int right, int v, vector<int>& tree) {
    if (right - left == 1) {
        tree[v] = 1;
        return;
    }
    int m = (left + right) / 2;
    build(left, m, v * 2, tree);
    build(m, right, v * 2 + 1, tree);
    tree[v] = tree[v * 2] + tree[v * 2 + 1];
}
int find(int left, int right, int v, int q, vector<int>& tree) {
    if (right - left == 1) return left;
    int m = (left + right) / 2;
    if (tree[v * 2] >= q) {
        return find(left, m, v * 2, q, tree);
    }
    else {
        return find(m, right, v * 2 + 1, q - tree[v * 2], tree);
    }

}
void remove(int left, int right, int v, int size, vector<int>& tree) {
    if (right - left == 1) {
        tree[v] = 0;
        return;
    }
    int m = (left + right) / 2;
    if (size < m) remove(left, m, v * 2, size, tree);
    else remove(m, right, v * 2 + 1, size, tree);
    tree[v] = tree[v * 2] + tree[v * 2 + 1];
}
int main()
{
    int N;
    cin >> N;
    vector <int> tree(4 * N);
    vector<int>Q(N);
    for (int i = 0; i < N; i++) {
        cin >> Q[i];
    }
    build(0, N, 1, tree);
    for (int i = 0; i < N;i++) {
        int size = find(0, N, 1, Q[i], tree);
        cout << size + 1 << ' ';
        remove(0, N, 1, size, tree);
    }
    return 0;
}