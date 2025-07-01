#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, W;
    cin >> n >> W;
    multiset<int> items;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        items.insert(x);
    }

    int boxes = 0;

    while (!items.empty()) {
        int space = W;
        auto it = items.upper_bound(space);
        if (it != items.begin()) --it;

        while (true) {
            if (*it <= space) {
                space -= *it;
                items.erase(it);
                if (items.empty()) break;
                it = items.upper_bound(space);
                if (it != items.begin()) --it;
                else break;
            } else {
                if (it == items.begin()) break;
                --it;
            }
        }
        boxes++;
    }

    cout << boxes << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
