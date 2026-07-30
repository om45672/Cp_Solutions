#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        int x,y; cin>>x>>y;
        if(x%y==0) cout<<"YES\n";
        else cout<<"NO\n";
    }
    return 0;
}
