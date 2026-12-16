#include <bits/stdc++.h>
using namespace std;
// most trash question i have ever seen __* *__

void solve() {
    int n, x;
    vector<int> sz;
    cin >> n >> x;
    for (int i=0; i<n; i++) {
        int p;
        cin >> p;
        sz.push_back(p);
    }

    for (int i=1; i<=n; i++) {
        int maxi=0;
        for (int pos=0; pos<=i; pos++) {
            int sum=0, cur=0;
            for (int j=0; j<i; j++) {
                if (j==pos) {
                    cur=max(cur, x);
                    sum+=cur;
                }
                cur=max(cur, sz[j]);
                sum+=cur;
            }
            if (pos==i) {
                cur=max(cur, x);
                sum+=cur;
            }

            maxi=max(maxi, sum);
        }
        cout << maxi << " ";
    }
    cout << "\n";
}
int main() {
	ios_base::sync_with_stdio(false);
    int w;
    cin >> w;
    while (w--) {
        solve();
    }
}
