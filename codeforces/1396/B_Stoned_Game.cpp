#include<bits/stdc++.h>
using namespace std;
#define int long long
int n;
void solve(){
    cin>>n;
    int maxi = 0,total =0;
    for(int i=0;i<n;++i){
        int x; cin>>x;
        maxi = max(maxi,x);
        total+=x;
    }
    if((2*maxi>total) or (total&1)) cout<<"T\n";
    else cout<<"HL\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}