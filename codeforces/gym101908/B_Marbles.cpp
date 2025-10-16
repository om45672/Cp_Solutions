#include<bits/stdc++.h>
using namespace std;
#define int long long

int dp[101][101];

int f(int i,int j){
    int &ans = dp[i][j];
    if(ans!=-1) return ans;
    ans =0;
    set<int> st;
    for(int u=1;u<i;++u) if(i-u!=j) st.insert(f(i-u,j));
    for(int u=1;u<j;++u) if(j-u!=i) st.insert(f(i,j-u));
    for(int u=1;u<min(i,j);++u) st.insert(f(i-u,j-u));
    while(st.count(ans)) ans++;
    return ans;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n; cin>>n;
    memset(dp,-1,sizeof(dp));
    int ans =0;
    while(n--){
        int l,r; cin>>l>>r;
        ans^=f(l,r);
    }
    cout<<(ans?'Y':'N')<<endl;
    return 0;
}