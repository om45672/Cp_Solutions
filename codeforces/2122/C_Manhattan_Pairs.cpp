/**
 *    author:  tourist
 *    created: 19.07.2025 07:38:38
**/
#include <bits/stdc++.h>

using namespace std;

#ifdef LOCAL
#include "algo/debug.h"
#else
#define debug(...) 42
#endif

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int tt;
  cin >> tt;
  while (tt--) {
    int n;
    cin >> n;
    vector<int> x(n), y(n);
    for (int i = 0; i < n; i++) {
      cin >> x[i] >> y[i];
    }
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) {
      return x[i] < x[j];
    });
    sort(order.begin(), order.begin() + n / 2, [&](int i, int j) {
      return y[i] < y[j];
    });
    sort(order.begin() + n / 2, order.end(), [&](int i, int j) {
      return y[i] < y[j];
    });
    for (int i = 0; i < n / 2; i++) {
      cout << order[i] + 1 << " " << order[n - 1 - i] + 1 << '\n';
    }
  }
  return 0;
}
