#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 1e9+7;

int n, m;
vector<vector<int>> adj;
vector<int> subtree;
vector<int> fac;
vector<long long> contri;

void dfs(int u, int p){
    subtree[u] = 1;
    for(int v : adj[u]){
        if(v == p) continue;
        dfs(v, u);
        subtree[u] += subtree[v];

        long long down = subtree[v];
        long long up = n - down;
        contri.push_back(down * up);
    }
}

void solve(){
    cin >> n;
    adj.assign(n, {});
    subtree.assign(n, 0);
    contri.clear();

    for(int i = 1; i < n; ++i){
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(0, -1);

    cin >> m;
    fac.resize(m);
    for(auto &x : fac) cin >> x;

    sort(fac.begin(), fac.end());
    sort(contri.begin(), contri.end());

    while((int)fac.size() > (int)contri.size()){
        fac[fac.size() - 2] =
            (fac[fac.size() - 2] * fac.back()) % mod;
        fac.pop_back();
    }

    int ans = 0;
    int i = (int)contri.size() - 1;
    int j = (int)fac.size() - 1;

    while(i >= 0){
        long long mul = 1;
        if(j >= 0) mul = fac[j--];
        ans = (ans + (contri[i] % mod) * mul) % mod;
        --i;
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while(t--) solve();

    return 0;
}
