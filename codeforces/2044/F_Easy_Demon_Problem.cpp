#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m,q;
vector<int> a,b;
void solve(){
    cin>>n>>m>>q;
    a.resize(n),b.resize(m);
    int suma = 0,sumb=0,total=0;
    for(auto& it: a){
        cin>>it;
        suma+=it;
    }
    for(auto& it: b){
        cin>>it;
        sumb+=it;
        total+=(it*suma);
    }
    unordered_map<int,int> in_a,in_b;
    for(auto& it: a) in_a[it-suma] = 1;
    for(auto& it: b) in_b[it-sumb] = 1;
    while(q--){
        int x; cin>>x;
        bool neg = x<0;
        x = llabs(x);
        bool found = 0;
        for(int i=1;i*i<=x;++i){
            if(x%i==0){
                int a = x/i;
                int b = i;
                if(!neg){
                    vector<pair<int,int>> vec = {{a,b},{-a,-b},{b,a},{-b,-a}};
                    for(auto& [x,y]: vec){
                        if((in_a[x]==1) and (in_b[y]==1)){
                            found = 1;
                            break;
                        }
                    }
                }
                else{
                    vector<pair<int,int>> vec = {{-a,b},{b,-a},{a,-b},{-b,a}};
                    for(auto& [x,y]: vec){
                        if((in_a[x]==1) and (in_b[y]==1)){
                            found = 1;
                            break;
                        }
                    }
                }
            }
        }
        cout<<(found?"YES\n":"NO\n");
    }
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin>>t;
    while(t--) solve();
    return 0;
}