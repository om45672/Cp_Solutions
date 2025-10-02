#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll count_subarrays_with_sum(const vector<ll>& v, ll target) {
    map<ll,ll> cnt;
    cnt[0] = 1;
    ll sum = 0, ans = 0;
    for (ll x : v) {
        sum += x;
        auto it = cnt.find(sum - target);
        if (it != cnt.end())
            ans += it->second;
        cnt[sum]++;
    }
    return ans;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; 
    cin >> T;
    while (T--) {
        int n;
        ll S, X;
        cin >> n >> S >> X;
        vector<ll> a(n);
        for (int i = 0; i < n; i++)
            cin >> a[i];

        ll answer = 0;
        int i = 0;

        while (i < n) {

            if (a[i] > X) { 
                i++; 
                continue;
            }

            int j = i;
            while (j < n && a[j] <= X) j++;

            vector<ll> block(a.begin() + i, a.begin() + j);
            ll total = count_subarrays_with_sum(block, S);


            ll bad = 0;
            int start = 0;
            for (int k = 0; k <= (int)block.size(); k++) {
                if (k == (int)block.size() || block[k] == X) {

                    if (k - start > 0) {
                        vector<ll> run(block.begin() + start,
                                       block.begin() + k);
                        bad += count_subarrays_with_sum(run, S);
                    }
                    start = k+1;
                }
            }

            answer += (total - bad);
            i = j;
        }

        cout << answer << "\n";
    }
    return 0;
}
