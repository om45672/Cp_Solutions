#include<bits/stdc++.h>
using namespace std;
int fibo(int n){
    if(n==1) return n;
    if(n==2) return n;
    return fibo(n-1)+fibo(n-2);
}
int main(){
    int t;
    cin>>t;
    while(t--){
        int n,m;
        cin>>n>>m;
        int hf = fibo(n);
        int shf = fibo(n-1);
        string s = "";
        while(m--){
           int l,m,q;
           cin>>l>>m>>q;
           int maxi = max(l,max(q,m));
           if(l>=hf && m>=hf && q>=hf){
            if(maxi>=(hf+shf)){
               s+="1";
            }
            else s+="0";
           }
           else s+="0";
        }
        cout<<s<<endl;
    }
    return 0;
}