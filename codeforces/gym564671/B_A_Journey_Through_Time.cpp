#include <bits/stdc++.h>
const int mod = 1e9+7;
#define int long long
using namespace std;

void solve() {
    int n,m;
    cin>>n>>m;
    vector<pair<int,int>> vec(n);
    for(int i = 0; i<n; ++i) cin>>vec[i].first>>vec[i].second;
    sort(begin(vec),end(vec));
    vec.erase(unique(begin(vec),end(vec)),end(vec));
    int hi = 0, st = 0, end = 0;
    multiset<int> ms;
    for(int i = 0; i < n; i++){
        while(vec[i].first - vec[st].first > m){
            ms.erase(ms.find(vec[st].second - vec[st].first));
            st++;
        }
        if(ms.size() > 0){
            int score = vec[i].first + vec[i].second + *ms.rbegin();
            if(score > hi) hi = score;
        } 
        ms.insert(vec[i].second - vec[i].first);
    }
    cout << hi << '\n';
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}