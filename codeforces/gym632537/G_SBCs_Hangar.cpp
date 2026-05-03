#include<bits/stdc++.h>
using namespace std;
#define int long long

int c[51][51];
void init(){
    for (int i = 0; i <= 50;++i){
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i;++j){
            c[i][j] = c[i - 1][j] + c[i - 1][j - 1];
        }
    }
}
int n, k;
vector<int> a;
int Get(int lim){
    int ans = 0, curr_k = k;
    for (int i = n - 1; i >= 0;--i){
        if(curr_k==0)
            break;
        if(a[i]<=lim){
            ans += c[i][curr_k];
            lim -= a[i];
            curr_k--;
        }
    }
    if(curr_k==0)
        ans++;
    return ans;
}
void solve(){
    cin >> n >> k;
    a.resize(n);
    for(auto& it: a)
        cin >> it;
    sort(begin(a), end(a));
    int l, r;
    cin >> l >> r;
    cout << Get(r) - Get(l-1) << endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    init();
    solve();
    return 0;
}

