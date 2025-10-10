#include <bits/stdc++.h>
using namespace std;
#define int long long

int n, m;
vector<vector<int>> adj, Radj;
vector<int> comp, vis;
stack<int> st;

int neg(int x) {
    return x < m ? x + m : x - m;
}

void dfs1(int u) {
    vis[u] = 1;
    for (auto v : adj[u])
        if (!vis[v]) dfs1(v);
    st.push(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (auto v : Radj[u])
        if (comp[v] == -1) dfs2(v, c);
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> m;

    vector<int> door_status(n);
    for (int i = 0; i < n; i++) cin >> door_status[i];

    vector<vector<int>> switches(m);
    for (int i = 0; i < m; i++) {
        int x; cin >> x;
        switches[i].resize(x);
        for (int j = 0; j < x; j++) {
            cin >> switches[i][j];
            switches[i][j]--;
        }
    }

    vector<pair<int,int>> controller(n, {-1,-1});
    for (int sw = 0; sw < m; sw++) {
        for (auto room : switches[sw]) {
            if (controller[room].first == -1)
                controller[room].first = sw;
            else
                controller[room].second = sw;
        }
    }

    adj.assign(2 * m, {});
    Radj.assign(2 * m, {});

    auto add = [&](int u, int v) {
        adj[u].push_back(v);
        Radj[v].push_back(u);
    };

    for (int room = 0; room < n; room++) {
        int s1 = controller[room].first;
        int s2 = controller[room].second;
        int state = door_status[room];

        if (state == 1) {
            add(s1, s2);
            add(s2, s1);
            add(neg(s1), neg(s2));
            add(neg(s2), neg(s1));
        } else {
            add(s1, neg(s2));
            add(s2, neg(s1));
            add(neg(s1), s2);
            add(neg(s2), s1);
        }
    }

    vis.assign(2 * m, 0);
    for (int i = 0; i < 2 * m; i++)
        if (!vis[i]) dfs1(i);

    comp.assign(2 * m, -1);
    int c = 0;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (comp[u] == -1) dfs2(u, c++);
    }

    for (int i = 0; i < m; i++) {
        if (comp[i] == comp[neg(i)]) {
            cout<<"NO"<<endl;
            return 0;
        }
    }
    cout <<"YES"<<endl;
    return 0;
}
