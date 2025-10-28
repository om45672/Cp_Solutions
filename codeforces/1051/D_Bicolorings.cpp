#include<bits/stdc++.h>
using namespace std;
int const mod=998244353;int i,n,k,a[2008]={0,2},b[2008]={0,0,2};
int main(){
 scanf("%d %d",&n,&k);
 while (--n) 
  for (i=k;i>0;i--) 
   a[i]=((a[i]+a[i-1])%mod+2*b[i]%mod)%mod,
   b[i]=((b[i]+b[i-2])%mod+2*a[i-1]%mod)%mod;
 printf("%d",(a[k]+b[k])%mod);
 return 0;
}