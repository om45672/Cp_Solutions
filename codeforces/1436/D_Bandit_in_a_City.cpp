#include <bits/stdc++.h>
using namespace std;
#define int long long 

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> p(n, -1), siz(n, 1),a(n);
    for (int i = 1; i < n;++i){
        cin >> p[i];
        siz[--p[i]] = 0;
    }
    for (int i = 0; i < n;++i)
        cin >> a[i];
    int ans = 0;
    for (int i = n - 1;;--i){
        ans = max(ans, (a[i] + siz[i] - 1) / siz[i]);
        if(i==0)
            break;
        a[p[i]] += a[i];
        siz[p[i]] += siz[i];
    }
    cout << ans << '\n';
    return 0;
}