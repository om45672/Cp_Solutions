#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
#define pii pair<int, int>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> mat(n), dist(n, vector<int>(2 * n + 5, 5000));
    dist[0][0] = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < 2 * i + 1; j++){
            int t;
            cin >> t;
            mat[i].push_back(t);
        }
    } 

    int tX, tY;
    cin >> tX >> tY;

    auto isValid = [&](int x, int y){
        if((x % 2) == 0){
            return mat[x][y] == (4 - (y % 4));
        }
        else{
            return mat[x][y] == (y % 4 + 1);
        }
    };

    queue<pii> q;
    auto insert = [&](int x, int y, int a, int b){
        if(x >= 0 && x < n && y >= 0 && y <= 2 * x + 1 && isValid(x, y) && dist[x][y] == 5000){
            q.push({x, y});
            dist[x][y] = dist[a][b] + 1;
        }    
    };

    if(isValid(0, 0)) q.push({0, 0});
    while(!q.empty()){
        auto [x, y] = q.front();
        q.pop();
        if((y % 2) == 0){
            //up cell
            insert(x + 1, y + 1, x, y);
            insert(x, y - 1, x, y);
            insert(x, y + 1, x, y);
        }
        else{
            //down cell
            insert(x - 1, y - 1, x, y);
            insert(x, y - 1, x, y);
            insert(x, y + 1, x, y);
        }
    }
    
    if(dist[tX - 1][tY - 1] == 5000) cout << -1;
    else cout << dist[tX - 1][tY - 1];
    // cout << '\n';
    // for(int i = 0; i < n; i++){
    //     for(int & j : dist[i]) cout << j << " ";
    //     cout << '\n';
    // }
    // cout << "Hello1\n";
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}