#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

// Main Function
void solve() {
    int n, k, q;
    cin >> n >> k >> q;

    vi a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        a[i] -= (i + 1);
    }

    vector<int> comp = a;
    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());
    for (int &x : a)
        x = lower_bound(comp.begin(), comp.end(), x) - comp.begin();

    int m = comp.size();
    vector<int> freq(m, 0);
    unordered_map<int,int> cntFreq;

    int maxFreq = 0;

    auto add = [&](int x) {
        int old = freq[x];
        if (old) cntFreq[old]--;
        freq[x]++;
        cntFreq[old + 1]++;
        maxFreq = max(maxFreq, old + 1);
    };
    auto remove = [&](int x) {
        int old = freq[x];
        cntFreq[old]--;
        freq[x]--;
        if (freq[x]) cntFreq[old - 1]++;
        while (maxFreq && cntFreq[maxFreq] == 0) maxFreq--;
    };

    int N = n - k + 1;
    vi g(N);
    for (int i = 0; i < k; i++) add(a[i]);
    g[0] = k - maxFreq;
    for (int i = k; i < n; i++) {
        add(a[i]);
        remove(a[i - k]);
        g[i - k + 1] = k - maxFreq;
    }

    vi nxt(N, N);
    stack<int> st;
    for (int i = 0; i < N; i++) {
        while (!st.empty() && g[st.top()] > g[i]) {
            nxt[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }

    const int LOG = 18;
    vector<vi> up(LOG,vi(N));
    vector<vi> sum(LOG, vi(N));

    for (int i = 0; i < N; i++) {
        up[0][i] = nxt[i];
        sum[0][i] = 1LL * g[i] * (nxt[i] - i);
    }

    for (int p = 1; p < LOG; p++) {
        for (int i = 0; i < N; i++) {
            up[p][i] = (up[p-1][i] < N ? up[p-1][ up[p-1][i] ] : N);
            sum[p][i] = sum[p-1][i] +
                        (up[p-1][i] < N ? sum[p-1][ up[p-1][i] ] : 0);
        }
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        int L = l - 1;
        int R = r - k;

        int ans = 0;
        int cur = L;

        for (int p = LOG - 1; p >= 0; p--) {
            if (cur < N && up[p][cur] <= R) {
                ans += sum[p][cur];
                cur = up[p][cur];
            }
        }
        if (cur <= R)
            ans += 1LL * g[cur] * (R - cur + 1);
        cout<<ans<<endl;
    }
}


signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}