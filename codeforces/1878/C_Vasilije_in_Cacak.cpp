#include<bits/stdc++.h>
using namespace std;
#define int long long
void solve(){
    int n,k,x; cin>>n>>k>>x;
    int sum  =k*(k+1)/2;
    int sumend = n*(n+1)/2;
    int a= n-k;
    sumend-=(a*(a+1)/2);
    if(x>=sum and x<=sumend) {
        cout<<"YES"<<endl;
    }
    else cout<<"NO"<<endl;
}

signed main(){
    int t; cin>>t;
    while(t--) solve(); 
    return 0;
}