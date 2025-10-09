#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 8001,maxg = 3001,INF = 1e17;
int psum[maxn]; int dp[maxg][maxn];

void dnc(int i,int l,int r,int optl,int optr){
    if(l>r) return ;
    int mid = (l+r)>>1;
    pair<int,int> best = {INF,1};
    for(int j=optl;j<min(mid,optr+1);++j){
        int sum = (psum[mid]-psum[j])*(mid-j);
        best = min(best,make_pair(sum+dp[i-1][j],j));
    }
    dp[i][mid] = best.first;
    int opt = best.second;
    dnc(i,l,mid-1,optl,optr);
    dnc(i,mid+1,r,opt,optr);
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,g; cin>>n>>g;
    for(int i=1;i<=n;++i){
        cin>>psum[i];
        psum[i]+=psum[i-1];
    }
    for(int j=0;j<=n;++j) dp[0][j] = INF;
    dp[0][0] = 0;
    for(int i=1;i<=g;++i) dnc(i,1,n,0,n-1);
    cout<<dp[g][n]<<endl;
    return 0;
}