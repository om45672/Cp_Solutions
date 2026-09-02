// alt. app by um_nik..
// min wt vertex cover (just brute force se ho gaya bc...)
// no need of meet in the middle , dumbbb
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cmath>
#include <vector>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <ctime>
#include <cassert>
#include <complex>
#include <string>
#include <cstring>
#include <chrono>
#include <random>
#include <bitset>
#include <array>
using namespace std;

#ifdef LOCAL
	#define eprintf(...) {fprintf(stderr, __VA_ARGS__);fflush(stderr);}
#else
	#define eprintf(...) 42
#endif

using ll = long long;
using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;
template<typename T>
using pair2 = pair<T, T>;
using pii = pair<int, int>;
using pli = pair<ll, int>;
using pll = pair<ll, ll>;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll myRand(ll B) {
	return (ull)rng() % B;
}

#define pb push_back
#define mp make_pair
#define all(x) (x).begin(),(x).end()
#define fi first
#define se second

clock_t startTime;
double getCurrentTime() {
	return (double)(clock() - startTime) / CLOCKS_PER_SEC;
}

const int INF = (int)1e9;
const int N = 41;
int n, m;
int a[N];
bool G[N][N];
bool used[N];
int deg[N];
int ans = INF;

void take(int v) {
	used[v] = 1;
	for (int u = 0; u < n; u++)
		if (!used[u] && G[v][u])
			deg[u]--;
}
void untake(int v) {
	used[v] = 0;
	for (int u = 0; u < n; u++)
		if (!used[u] && G[v][u])
			deg[u]++;
}

void brute(int score) {
	int V = -1;
	for (int v = 0; v < n; v++) if (!used[v]) {
		if (V == -1 || deg[v] > deg[V])
			V = v;
	}
	if (V == -1 || deg[V] == 0) {
		ans = min(ans, score);
		return;
	}
	if (deg[V] == 1) {
		for (int v = 0; v < n; v++) if (!used[v]) {
			int u = v + 1;
			while(u < n && (used[u] || !G[v][u])) u++;
			if (u == n) continue;
			score += min(a[v], a[u]);
		}
		ans = min(ans, score);
		return;
	}
	take(V);
	brute(score + a[V]);
	untake(V);
	vector<int> taken;
	for (int v = 0; v < n; v++) if (!used[v] && G[V][v]) {
		take(v);
		score += a[v];
		taken.push_back(v);
	}
	brute(score);
	reverse(all(taken));
	for (int v : taken) untake(v);
}

int main()
{
	startTime = clock();
//	freopen("input.txt", "r", stdin);
//	freopen("output.txt", "w", stdout);

	scanf("%d%d", &m, &n);
	int x, y;
	scanf("%d", &x);
	x--;
	used[x] = 1;
	for (int i = 1; i < m; i++) {
		scanf("%d", &y);
		y--;
		G[x][y] = G[y][x] = 1;
		x = y;
	}
	for (int i = 0; i < n; i++)
		scanf("%d", &a[i]);
	used[y] = 1;
	int score = 0;
	for (int v = 0; v < n; v++) {
		if (G[v][v]) used[v] = 1;
		if (used[v]) {
			score += a[v];
		}
	}
	for (int v = 0; v < n; v++) if (!used[v]) {
		for (int u = 0; u < n; u++) if (!used[u] && G[v][u])
			deg[u]++;
	}
	brute(score);
	printf("%d\n", ans);

	return 0;
}
