#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

const long long INF = LLONG_MAX;


struct HE {
    long long dist;
    int v;
    int parent;
    int removal;

    bool operator>(const HE& other) const {
        return dist > other.dist;
    }
};

struct Graph {
    int n;
    vector<vector<pair<int, int>>> L;

    Graph(int n) : n(n), L(n + 1) {}

    void addEdge(int u, int v, int w) {
        L[u].push_back(make_pair(v, w));
    }

    pair<long long, vector<int>> findsecond(int start, int finish) {

        vector<int> removal_count(n + 1, 0);
        vector<long long> dist1(n + 1, INF);
        vector<long long> dist2(n + 1, INF);
        vector<pair<int, int>> parent1(n + 1, make_pair(-1, -1));
        vector<pair<int, int>> parent2(n + 1, make_pair(-1, -1));
        priority_queue<HE, vector<HE>, greater<HE>> pq;

        dist1[start] = 0;
        pq.push({ 0, start, -1, -1 });

        while (!pq.empty()) {
            HE cur = pq.top();
            pq.pop();

            int v = cur.v;
            long long d = cur.dist;
            int parent = cur.parent;
            int parent_rem = cur.removal;

            removal_count[v]++;

            if (removal_count[v] == 1) {
                dist1[v] = d;
                parent1[v] = make_pair(parent, parent_rem);
                if (v == finish && removal_count[finish] == 2) {
                    break;
                }
            }
            else if (removal_count[v] == 2) {
                dist2[v] = d;
                parent2[v] = make_pair(parent, parent_rem);

                if (v == finish) {
                    break;
                }
            }
            else {
                continue;
            }
            for (size_t i = 0; i < L[v].size(); i++) {
                int u = L[v][i].first;
                int w = L[v][i].second;
                pq.push({ d + w, u, v, removal_count[v] });
            }
        }
        vector<int> path;
        if (dist2[finish] != INF) {
            int cur = finish;
            int cur_rem = 2;

            while (cur != -1) {
                path.push_back(cur);
                pair<int, int> next;
                if (cur_rem == 1) {
                    next = parent1[cur];
                }
                else {
                    next = parent2[cur];
                }

                int next_v = next.first;
                int next_rem = next.second;

                cur = next_v;
                cur_rem = next_rem;
            }

            reverse(path.begin(), path.end());
        }

        return make_pair(dist2[finish], path);
    }
};

int main() {
    ifstream in("input.in");
    ofstream out("output.out");

    int n, m;
    in >> n >> m;

    Graph g(n);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        in >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    int A, B;
    in >> A >> B;

    pair<long long, vector<int>> result = g.findsecond(A, B);
    long long length = result.first;
    vector<int> path = result.second;

    out << length << endl;

    for (size_t i = 0; i < path.size(); i++) {
        out << path[i] << " ";
    }


    return 0;
}