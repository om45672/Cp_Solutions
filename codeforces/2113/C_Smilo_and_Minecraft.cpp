#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m,k;
void solve(){
    cin>>n>>m>>k;
    vector<string> grid(n);
    int total = 0;
    using T = pair<int,int>;
    queue<T> q;
    for(int i=0;i<n;++i){
        cin>>grid[i];
    }
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            total+=(grid[i][j] =='g');
            if(grid[i][j] =='.') q.push(make_pair(i,j));
        }
    }
    if(q.empty()){
        cout<<0<<endl;
        return ;
    }
    vector<vector<int>> pref(n+1,vector<int>(m+1,0));    
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            pref[i][j] = (grid[i-1][j-1]=='g')+pref[i-1][j]+pref[i][j-1]-pref[i-1][j-1];
        }
    }
    int ans = 0;
    while(!q.empty()){
        auto [x,y] = q.front(); q.pop();
        int x1 = max(0LL,x-(k-1));
        int x2 = min(n-1,x+(k-1));
        int y1 = max(0LL,y-(k-1));
        int y2 = min(m-1,y+(k-1));
        int destroyed = pref[x2+1][y2+1]-pref[x1][y2+1]-pref[x2+1][y1]+pref[x1][y1];
         ans = max(ans,total-destroyed);
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}