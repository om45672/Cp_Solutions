#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n,k; cin>>n>>k;
    vector<int> a(n),b(n);
    for(auto& it: a) cin>>it;
    for(auto& it: b) cin>>it;
    sort(rbegin(a),rend(a));
    sort(all(b));
    int i = 0,j=0;
    int ans =0;
    while(i<n and j<n){
        int x = b[i]+1;
        int y = a[j]*x;
        y+=b[i];
        if(y>k){
            j++;
        }
        else{
            ans++;
            i++;
            j++;
        }
    }
    cout<<ans<<endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
