#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;


void solve() {
    int x, k;
    cin >> x >> k;
    if(x != 1){     
        if(k != 1){
            cout << "NO\n";
            return;
        } 
        for(int i = 2; i*i <= x; i++){
            if(x % i == 0){
                cout << "NO\n";
                return;
            }
        }   
    }
    else{
        int newNum = 0;
        while(k--){
            newNum = newNum*10 + 1;
                
        }
        if(newNum == 1){
            cout << "NO\n";
            return;
        }
        for(int i = 2; i*i <= newNum; i++){
            if(newNum % i == 0){
                cout << "NO\n";
                return;
            }
        }   
    }
    cout << "YES\n";
    return;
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