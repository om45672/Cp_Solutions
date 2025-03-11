#include<bits/stdc++.h>
using namespace std;
#define fast_cin() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL)
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<vector<int>> vvi;
#define fors(s,e) for(int i=s;i<e;i++)
#define forn(x) for(int i = 0; i<x; i++)
#define all(x) x.begin(), x.end()
#define ln "\n"
#define dbg(x) cout<<#x<<" = "<<x<<ln
#define fi first
#define se second
#define yes cout<<"YES";
#define no cout<<"NO";

bool check(int a,int b,int c){
    return ((a+b>c) and (a+c>b) and (b+c>a));
}

void solve(){
    int x;
    cin>>x;
    int low = 1;
    int high = x;
    int mid;

    while (low<=high){
        mid = low + (high-low)/2;
        if(check(x,mid,x^mid)){
            cout<<mid;
            return;
        }
        else low = mid+1;
    }
    cout<<-1;
}

int main(){
    fast_cin();
    int t;
    cin>>t;
    while(t--){
        solve();
        cout<<ln;
    }
}