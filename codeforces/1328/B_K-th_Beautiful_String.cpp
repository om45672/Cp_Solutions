#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;
    k--;
    int i = 2;
    while(k){
        if(k >= i - 1){
            k-= i - 1;
            i++;
        }
        else{
            break;
        }
    }
    string temp(n, 'a');
    temp[i - 1] = 'b';
    temp[k] = 'b';
    reverse(all(temp));
    k = 0;
    cout << temp << '\n';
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