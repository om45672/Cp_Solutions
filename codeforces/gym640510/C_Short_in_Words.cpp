#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;

        int swaps = 0;
        vector<int> arr(n);
        vector<int> mp(n + 5, 0);

        for (int i = 0; i < n; i++) {
            cin >> arr[i];
            mp[arr[i]] = i;
        }

        for (int i = 0; i < n; i++) {
            if (arr[i] != i + 1) {
                swaps++;

                int correctIdx = mp[i + 1];
                int tmp = arr[i];

                arr[i] = arr[correctIdx];
                arr[correctIdx] = tmp;

                mp[tmp] = correctIdx;
                mp[i + 1] = i;
            }
        }

        if (swaps <= k && (k - swaps) % 2 == 0)
            cout << "Yes\n";
        else
            cout << "No\n";
    }
    return 0;
}
