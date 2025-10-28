#include<bits/stdc++.h>
using namespace std;
// #define int long long
const int N = 1001*1001;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> arr(n, 0);
    for(int i = 0; i < n; i++){
        cin >> arr[i];
        arr[i] %= k;
        if(arr[i] == 0){
            cout << "YES\n";
            return;
        }
    } 
    if(n>k){
        cout<<"YES\n";
        return ;
    }
    bitset<2001> avail; avail[0] = 1;
    for(int & i : arr){
        avail = avail | (avail<<i);
        avail = avail | (avail>>k);
    }
    if(avail[k]) cout << "YES\n";
    else cout << "NO\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}