#include <bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 35001, maxk = 101, INF = 1e17;

int dp[maxk][maxn];
int a[maxn];
int pre[maxn], nxt[maxn], lst[maxn];
int L=1,R=0,curCost=0;
int compute_cost(int l, int r) {
    while(L<l){ if(nxt[L]<=R) curCost-=nxt[L]-L; L++; }
    while(L>l){ --L; if(nxt[L]<=R) curCost+=nxt[L]-L; }
    while(R<r){ ++R; if(pre[R]>=L) curCost+=R-pre[R]; }
    while(R>r){ if(pre[R]>=L) curCost-=R-pre[R]; R--; }
    return curCost;
}
void dnc(int i,int l,int r,int optl,int optr){
    if(l>r) return;
    int mid = (l+r)>>1;
    pair<long long,int> best = {INF,-1};
    for(int j=optl;j<min(mid,optr+1);++j){
        int cost = compute_cost(j+1, mid);
        best = min(best, make_pair(cost + dp[i-1][j], j));
    }
    dp[i][mid] = best.first;
    int opt = best.second;
    dnc(i,l,mid-1,optl,opt);
    dnc(i,mid+1,r,opt,optr);
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,k; cin>>n>>k;
    for(int i=1;i<=n;++i) cin>>a[i];
    memset(lst,0,sizeof(lst));
    for(int i=1;i<=n;++i){
        pre[i] = lst[a[i]];
        lst[a[i]] = i;
        dp[0][i] = INF;
    }
    dp[0][0] = 0;
    memset(lst,0,sizeof(lst));
    for(int i=n;i>=1;--i){
        nxt[i] = lst[a[i]]?lst[a[i]]:n+1;
        lst[a[i]] = i;
    }

    for(int i=1;i<=k;++i) dnc(i,1,n,0,n-1);
    cout<<dp[k][n]<<endl;
}
