#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 1e9+7;
int m,d;
string a,b;
int dp[2001][2][2001];
int f(string& num,int idx=0,bool tight = 1,int curr_mod = 0){
if(idx==(int)num.size()) return curr_mod==0;
int &ans = dp[idx][tight][curr_mod];
if(ans!=-1) return ans;
ans = 0;
int lim = tight?(num[idx]-'0'):9;
if((idx+1)%2==0){
if(d<=lim){
bool newtight = tight and (d==lim);
ans = (ans+f(num,idx+1,newtight,(curr_mod*10+d)%m))%mod;
}
}
else{
for(int i=0;i<=lim;++i){
if(i==d) continue;
bool newtight = tight and (i==lim);
ans = (ans+f(num,idx+1,newtight,(curr_mod*10+i)%m))%mod;
}
}
return ans;
};
string dec(string s) {
int n = s.size();
int i = n - 1;
while(i >= 0 && s[i] == '0') {
s[i] = '9';
i--;
}
if(i >= 0) s[i]--;
if(s.size() > 1 && s[0] == '0') s = s.substr(1);
return s;
}
void solve(){
cin>>m>>d;
cin>>a>>b;
string sa = dec(a);
if(sa.size() < b.size()) sa = string(b.size() - sa.size(), '0') + sa;
memset(dp,-1,sizeof(dp));
int bb = f(b)%mod;
memset(dp,-1,sizeof(dp));
int aa = f(sa)%mod;
cout<<(bb-aa+mod)%mod<<endl;
}
signed main(){
ios::sync_with_stdio(0);
cin.tie(0);
int t = 1;
while(t--) solve();
return 0;
}
