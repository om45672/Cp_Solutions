#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n; cin>>n;
    string s; cin>>s;
    map<char,int> mpp;
    for(auto& it: s) mpp[it]++;
    cout<<n-mpp[s.back()]<<endl;
}

signed main(){
    int t; cin>>t; while(t--) solve();
    return 0;
}