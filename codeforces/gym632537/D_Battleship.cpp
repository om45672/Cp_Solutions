#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
vector<vector<int>> vis(10,vector<int>(10,0));
int n; cin>>n;
for(int i=0;i<n;++i){
    int d,l,r,c; cin>>d>>l>>r>>c;
    --r;--c;
    if(d==0){
        for(int i=c;i<=c+l-1;++i){
            if(i>=10){
                cout<<"N\n";
                return ;
            }
            if(vis[r][i]){
                cout<<"N\n";
                return ;
            }
            vis[r][i]++;
        }
    }
    else{
        for(int i=r;i<=r+l-1;++i){
            if(i>=10){
                cout<<"N\n";
                return ;
            }
            if(vis[i][c]){
                cout<<"N\n";
                return ;
            }
            vis[i][c]++;
        }
        
    }
}
cout<<"Y\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}