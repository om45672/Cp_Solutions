#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;
int find(int x,int m){
    if(x <=0) return 0;
    int rem = x%m;
    int t = x/m;
    int ans = (m)*(m-1)*(t)/2;
    ans += (rem)*(rem+1)/2;
    return ans;
}
void solve() {
    int a,b,m;
    cin >>a>>b>>m;
   cout << find(b,m) - find(a,m)<<endl;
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