#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
// #include "debug.h"
#endif
#define int long long
using ll = long long;
using vi = vector<int>;
using pii = pair<int,int>;
const int MOD = 1e6 + 3;
#define fr(i,n) for(int i=0;i<(n);++i)
#define sz(x) (int)(x).size()
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0)

vector<int> fact, invfact;

int modpow(int a,int e){
    int r=1;
    while(e){
        if(e&1) r = (int)( (1LL*r*a) % MOD );
        a = (int)( (1LL*a*a) % MOD );
        e >>= 1;
    }
    return r;
}

void init_factorials(int n){
    fact.assign(n+1,1);
    invfact.assign(n+1,1);
    for(int i=1;i<=n;i++) fact[i] = fact[i-1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD-2);
    for(int i=n-1;i>=0;i--) invfact[i] = invfact[i+1] * (i+1) % MOD;
}
pair<int,int> get_count(const vi& a, const vi& b){
    int n = sz(a);
    int f = 0;
    int ways = 1;
    fr(i,n){
        int d = b[i] - a[i];
        if(d > 0){
            f += d;
            ways = (int)( (1LL * ways * invfact[d]) % MOD );
        }
    }
    if(f >= MOD) return {f, 0};
    ways = (int)( (1LL * ways * fact[f]) % MOD );
    return {f, ways};
}
tuple<int,int,vi> get_ops(const vi& aa, const vi& bb){
    vi a = aa;
    vi b = bb;
    int n = sz(a);
    int ops = 0;
    int ways = 1;
    int phase_dec = 0;

    while(true){
        bool can = true;
        fr(i,n){
            if((b[i] & 1) || (b[i]/2 < a[i])){
                can = false;
                break;
            }
        }
        if(can){
            ways = (1LL * ways * fact[phase_dec]) % MOD ;
            phase_dec = 0;
            fr(i,n) b[i] /= 2;
            ops++;
            continue;
        } else {
            bool size_block = false;
            fr(i,n){
                if(b[i]/2 < a[i]){
                    size_block = true;
                    break;
                }
            }
            if(size_block){
                return {ops, ways, b};
            }
            bool changed = false;
            fr(i,n){
                if(b[i] & 1){
                    b[i]--;
                    phase_dec++;
                    ops++;
                    changed = true;
                }
            }
            if(!changed){
                return {ops, ways, b};
            }
        }
    }
    return {ops, ways, b};
}

void solve(){
    int n; if(!(cin>>n)) return;
    vi a(n), b(n);
    fr(i,n) cin>>a[i];
    fr(i,n) cin>>b[i];

    bool first = false;
    fr(i,n){
        if(a[i]*2 > b[i]){
            first = true;
            break;
        }
    }
    if(first){
        auto [ops, ways] = get_count(a,b);
        cout<<ops<<" "<<ways<<"\n";
        return;
    }

    auto [ops, phase_ways, final_b] = get_ops(a,b);
    auto [add_ops, add_ways] = get_count(a, final_b);
    ops += add_ops;
    int ways =(1LL * phase_ways * add_ways) % MOD;
    cout<<ops<<" "<<ways<<endl;
}
//Main Function
signed main(){
    OmPatel();
    init_factorials(MOD-1);
    int T; cin>>T;
    while(T--) solve();
    return 0;
}
