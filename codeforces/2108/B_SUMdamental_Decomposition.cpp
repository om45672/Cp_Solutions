#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int ll
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)

void solve(){
    int n, x;
    cin >> n >> x;
    if(n == 1){
        if(x == 0) cout << -1 << "\n";
        else       cout << x  << "\n";
        return;
    }
    if(n == 2){
        if(x == 0)                        cout << 2      << "\n";
        else if((x & (x - 1)) != 0)      cout << x      << "\n";
        else if(x == 1)                  cout << 5      << "\n";
        else                             cout << x + 2  << "\n";
        return;
    }
    if(x == 0){
        if(n % 2 == 0) cout << n     << "\n";
        else           cout << n + 3 << "\n";
        return;
    }
    if(x == 1 && (n % 2) == 0){
        cout << n + 3 << "\n";
        return;
    }
    int pop = __builtin_popcount(x);
    if(pop >= n){
        cout << x << "\n";
        return;
    }
    if((n - pop) & 1) pop--;
    cout << x + (n - pop) << "\n";
}

signed main(){
    fastio();
    int t;
    cin >> t;
    while(t--) solve();
    return 0;
}
