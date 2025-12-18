#include <fstream>
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int main()
{
	ifstream in("in.txt");
	ofstream out("out.txt");
	int v, p;
	in >> v >> p;
	vector <int> villages(v);
	for (int i = 0; i < v; i++) {
		in >> villages[i];
	}
	vector <vector<int>> sums(v, vector<int>(v, 0));
	for (int i = 0; i < v; i++) {
		for (int j = i; j < v;j++) {
			int mid = (i + j) / 2;
			int sum = 0;
			for (int k = i; k <= j;k++) {
				sum += abs(villages[k] - villages[mid]);
			}
			sums[i][j] = sum;
		}
	}
	vector <vector<int>> F(p + 1, vector<int>(v, INT_MAX));
	for (int i = 0; i < v; i++) {
		F[1][i] = sums[0][i];
	}
	for (int k = 2; k <= p; k++) {
		for (int i = 0; i < v; i++) {
			for (int j = 0; j < i;j++) {
				if (F[k - 1][j] != INT_MAX) {
					F[k][i] = min(F[k][i], F[k - 1][j] + sums[j + 1][i]);
				}
			}
		}
	}
	int answ = F[p][v - 1];
	out << answ;
	in.close();
	out.close();
	return 0;
}