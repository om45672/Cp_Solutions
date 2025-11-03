#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;
void solve(){
    int n,c,d;
    cin>>n>>c>>d;
    vector<int> a(n);
    for(auto& it: a) cin>>it;
    sort(rbegin(a),rend(a));
    auto chk = [&](int mid)->bool{
       int m = min(n,mid+1);
       int sum = 0;
       for(int i=0;i<m;++i) sum+=a[i];
        int full = d/(mid+1);
        int rem = d%(mid+1);
        int total = sum*full;
        for(int i=0;i<rem and i<n;++i) total+=a[i];
        return total>=c;

    };
    int low = 0,high = INF;
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)){
            low = mid+1;
        }
        else high = mid-1;
    }
    if(high==INF){
        cout<<"Infinity\n";
    }
    else if(high==-1) cout<<"Impossible\n";
    else cout<<high<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}