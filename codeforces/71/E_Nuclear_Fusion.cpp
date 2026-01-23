#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)
string element[110]={"","H","He","Li","Be","B","C","N","O","F","Ne","Na","Mg","Al","Si","P","S","Cl","Ar","K","Ca","Sc","Ti","V","Cr","Mn","Fe","Co","Ni","Cu","Zn","Ga","Ge","As","Se","Br","Kr","Rb","Sr","Y","Zr","Nb","Mo","Tc","Ru","Rh","Pd","Ag","Cd","In","Sn","Sb","Te","I","Xe","Cs","Ba","La","Ce","Pr","Nd","Pm","Sm","Eu","Gd","Tb","Dy","Ho","Er","Tm","Yb","Lu","Hf","Ta","W","Re","Os","Ir","Pt","Au","Hg","Tl","Pb","Bi","Po","At","Rn","Fr","Ra","Ac","Th","Pa","U","Np","Pu","Am","Cm","Bk","Cf","Es","Fm"};
int n,m,pos[20],s1[20],s2[20];
bool flag; 
string s;
vi ans[20];
map<string,int> mp;
// Global
void dfs(int l=1,int sum=0,int r=1){
    if(r==(m+1)){
        flag = 1;
        return ;
    }
    if(s2[r]==sum){
        dfs(1,0,r+1);
        return ;
    }
    int pre = -1;
    for(int i=l;i<=n and !flag and s1[i]+sum<=s2[r];++i)
        if(pos[i]==-1 and s1[i]!=pre){
            pre = s1[i];
            pos[i]=r;
            dfs(l+1,s1[i]+sum,r);
            if(!flag) pos[i]=-1;
        }
}
// Main Function
void solve() {
    cin>>n>>m;
    rep(i,1,100) mp[element[i]] = i;
    rep(i,1,n) cin>>s,s1[i] = mp[s];
    rep(i,1,m) cin>>s,s2[i] = mp[s];
    sort(s1+1,s1+n+1);
    sort(s2+1,s2+m+1);
    rep(i,1,n) pos[i] = -1;
    dfs();
    if(flag){
        yes;
        rep(i,1,n) ans[pos[i]].pb(s1[i]);
        rep(i,1,m){
            cout<<element[ans[i][0]];
            rep(j,1,sz(ans[i])-1) cout<<"+"<<element[ans[i][j]];
            cout<<"->"<<element[s2[i]]<<endl;
        }
    }
    else no;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}