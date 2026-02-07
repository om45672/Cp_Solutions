#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n,k; cin>>n>>k;
    vector<int> a(n);
    map<int,int> mpp;
    for(int i=0;i<n;++i) cin>>a[i],mpp[a[i]]++;
    sort(begin(a),end(a));
    map<int,vector<int>> arr;
    for(auto& it: a){
         arr[it%k].push_back(it);
    }
    int odd = 0;
    int ans = 0;
    for(auto& [_,vec]: arr){
        int m = vec.size();
        if(m&1){
            odd++;
            if(m==1) continue;
            vector<int>  pref(m,0);
            for(int i=1;i<m;i+=2){
                pref[i] = (vec[i]-vec[i-1])/k;
                if(i>1) pref[i]+=pref[i-2];
            }
            vector<int> suff(m,0);
            for(int i=m-2;i>=0;i-=2){
                suff[i] = (vec[i+1]-vec[i])/k;
                if(i+2<m) suff[i]+=suff[i+2];
            }
            int mini = LLONG_MAX;
            for(int i=0;i<m;i+=2){
                int curr = 0;
                if(i) curr+=pref[i-1];
                if(i+1<m) curr+=suff[i+1];
                mini = min(mini,curr);
            }
            ans+=mini;
        }
        else{
            for(int i=1;i<m;i+=2){
                ans+=(vec[i]-vec[i-1])/k;
            }
        }
    }
    if(odd>1){
        cout<<-1<<endl;
        return ;
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}