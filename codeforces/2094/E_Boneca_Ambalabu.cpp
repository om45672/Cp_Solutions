#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin>>n;
    vector<int> a(n);
    for(auto& it:a) cin>>it;
    vector<int> freq(30,0);
    for(int i=0;i<n;i++){
        for(int j=0;j<30;j++){
            if((1<<j)&a[i]) freq[j]++;
        }
    }
    long long ans = 0;
    for(int i=0;i<n;i++){
        long long tmp_ans = 0;
        for(int j=0;j<30;j++){
            if((a[i]>>j)&1){
                tmp_ans+=(1LL<<j)*(n-freq[j]);
            }
            else tmp_ans+=(1LL<<j)*freq[j];
        }
        ans = max(ans,tmp_ans);
    }
    cout<<ans<<endl;
    return ;
}

signed main(){
    int tt=1;
    cin>>tt;
    while(tt--) solve();
    return 0;
}