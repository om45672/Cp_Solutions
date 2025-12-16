#include<bits/stdc++.h>
using namespace std;
#define int long long

int base_xor(int n){
    if (n < 0) return 0;
    if (n % 4 == 0) return n;
    if (n % 4 == 1) return 1;
    if (n % 4 == 2) return n + 1;
    return 0;
}
int get_xor(int l,int r){
    return base_xor(r)^base_xor(l-1);
}
int solve(){
    int l,r,i,k;
    cin>>l>>r>>i>>k;
    int total = get_xor(l,r);
    int power = 1LL<<i;
    int left =(l<=k)?0:(l-k+power-1)/power;
    int right = (r<k)?-1:(r-k)/power;
    if(left>right) return total;
    int cnt = right-left+1;
    int res =0;
    if(cnt&1) res^=k;
    int base = get_xor(left,right);
    res^=(base<<i);
    return total^res;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) cout<<solve()<<endl;
    return 0;
}