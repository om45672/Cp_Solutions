#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
const ll LINF = 1e18;
#define pb push_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define all(x) (x).begin(), (x).end()

// Global
int n, m;
vector<vector<pii>> adj;
vector<pair<string, int>> ans;
int T;
vector<int> par;
int find(int x) {
    return x == par[x] ? x : par[x] = find(par[x]);
}
void merge(int u, int v) {
    u = find(u), v = find(v);
    par[v] = u;
}

void solve() {
    ans.clear();
    T = 0;
    cin >> n >> m;
    par.resize(n);
    iota(all(par), 0);
    adj.assign(n, {});
    
    fr(i, m) {
        int u, v, t; cin >> u >> v >> t;
        --u, --v;
        adj[u].pb({v, t});
        adj[v].pb({u, t});
        merge(u, v);
    }
    if (find(0)!=find(n-1)){
        cout<<"inf"<<endl;
        return; 
    }

    vi vis(n, 0);
    vis[n - 1] = 1;
    while (!vis[0]) {
        int mini = LINF;
        fr(i, n) {
            if (vis[i]) {
                for (auto& edge : adj[i]) {
                    int v = edge.ff;
                    int wt = edge.ss;
                    if (!vis[v]) {
                        mini = min(mini, wt);
                    }
                }
            }
        }
        if (mini == LINF) break; 
        T += mini;
        string s(n, '1');
        fr(i, n) if (vis[i]) s[i] = '0';
        if(mini > 0) ans.pb({s, mini});
        fr(i, n) {
            if (vis[i]) {
                for (auto& edge : adj[i]) {
                    if (!vis[edge.ff]) {
                        edge.ss -= mini;
                    }
                }
            }
        }
        while(true) {
            bool added = false;
            fr(i, n) {
                if (vis[i]) {
                    for (auto& edge : adj[i]) {
                        int v = edge.ff;
                        if (!vis[v] && edge.ss == 0) {
                            vis[v] = 1;
                            added = true;
                        }
                    }
                }
            }
            if(!added) break;
        }
    }

    cout << T << " " << sz(ans) << endl;
    for (auto& it : ans) cout << it.ff << " " << it.ss << endl;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}