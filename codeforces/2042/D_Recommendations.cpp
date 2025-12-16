#include<bits/stdc++.h>
using namespace std;
#define int long long
const int inf  = (int)1e18;
int n;
struct R{
    int  l,r,idx;
};
vector<R> a;
void solve(){
    cin>>n;
    a.resize(n);
    map<pair<int,int>,int> freq;
    for(int i=0;i<n;++i){
        cin>>a[i].l>>a[i].r;
        a[i].idx = i;
        freq[make_pair(a[i].l,a[i].r)]++;
    }
    set<int> st;
    sort(begin(a),end(a),[&](const auto& x,const auto& y){
        if(x.l==y.l) return x.r>y.r;
        return x.l<y.l;
    });
    vector<int> ans(n,0);
    for(int i=0;i<n;++i){
        auto it = st.lower_bound(a[i].r);
        if(it!=st.end()) ans[a[i].idx]+=*it-a[i].r;
        st.insert(a[i].r);
    }
    st.clear();
    sort(begin(a),end(a),[&](const auto& x,const auto& y){
        if(x.r==y.r) return  x.l<y.l;
        return x.r>y.r;
    });
    for(int i=0;i<n;++i){
        auto it = st.upper_bound(a[i].l);
        if(it!=st.begin()){
            --it;
            ans[a[i].idx]+= a[i].l-*it;
        }
        st.insert(a[i].l);
    }
    for(auto& it: a){
        if(freq[make_pair(it.l,it.r)]>1) ans[it.idx] = 0;
    }
    for(auto& it: ans) cout<<it<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}