#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
#define fr(i,n) for(int i=0;i<n;++i)
void solve() {
    int n; cin>>n;
    string s; cin>>s;
    if(is_sorted(begin(s),end(s))){
        cout<<"Bob"<<endl;
        return ;
    }
    auto temp = s;
    sort(begin(temp),end(temp));
    vector<int> ans;
    fr(i,n){
        if(temp[i]!=s[i]) ans.push_back(i+1);
    }
    cout<<"Alice"<<endl;
    cout<<ans.size()<<endl;
    for(auto& it: ans) cout<<it<<" "; cout<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}