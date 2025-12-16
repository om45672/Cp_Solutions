#include<bits/stdc++.h>
using namespace std;
#define int long long

int n,m;
vector<int> a,b,c;

void solve(){
    cin>>n>>m;
    a.resize(n);
    b.resize(m);
    c.resize(m);

    for(auto& x: a) cin>>x;
    for(auto& x: b) cin>>x;
    for(auto& x: c) cin>>x;
    multiset<int> swords(a.begin(), a.end());

    vector<int> idx(m);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int x,int y){
        return b[x] < b[y];
    });

    int ans = 0;
    vector<int> zero; 
    vector<int> stage2_swords; 
    for(int id : idx){
        if(c[id] == 0){
            zero.push_back(id);
            continue;
        }

        while(!swords.empty() && *swords.begin() < b[id]){
            stage2_swords.push_back(*swords.begin());
            swords.erase(swords.begin());
        }

        if(swords.empty()) break;

        int x = *swords.begin();
        swords.erase(swords.begin());
        ans++;
        swords.insert(max(x, c[id]));
    }
    for(int x : swords) stage2_swords.push_back(x);

    sort(stage2_swords.begin(), stage2_swords.end());
    sort(zero.begin(), zero.end(), [&](int x,int y){
        return b[x] < b[y];
    });

    int i = 0, j = 0;
    while(i < (int)stage2_swords.size() && j < (int)zero.size()){
        if(stage2_swords[i] >= b[zero[j]]){
            ans++;
            i++;
            j++;
        } else {
            i++;
        }
    }

    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t; cin>>t;
    while(t--) solve();
    return 0;
}
