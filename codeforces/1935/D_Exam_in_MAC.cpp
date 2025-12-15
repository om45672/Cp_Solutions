#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,c;
vector<int> s;
void solve(){
    cin>>n>>c;
    s.resize(n);
    int total = 1LL*(c+1)*(c+2)/2;
    int A = 0,B=0,C=0;
    vector<int> odd,even;
    for(auto& it: s){
        cin>>it;
        if(it&1) odd.push_back(it);
        else even.push_back(it);
        if(it<=c) A+=(c-it+1);
        int l = max(0LL,it-c);
        int r = it/2;
        if(l<=r) B+=(r-l+1);
    }
    for(auto& it: s){
        int low = it;
        int high = 2*c-it;
        if(high<low) continue;
        const auto& arr = (it&1)?odd:even;
        C+=(upper_bound(begin(arr),end(arr),high)-lower_bound(begin(arr),end(arr),low));
    }
    cout<<total-A-B+C<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}