#include<bits/stdc++.h>
using namespace std;
#define int long long

class SegmentTree{
    private:
    vector<int> seg;
    public:
        SegmentTree(int n){
            seg.assign(4*n,0);
        }
        void build(vector<int>& a, int idx, int low, int high){
            if(low==high){
                seg[idx] = a[low];
            }
            else{
                int mid = (low+high)>>1;
                build(a,idx<<1,low,mid);
                build(a,idx<<1|1,mid+1,high);
                seg[idx] = min(seg[idx<<1],seg[idx<<1|1]);
            }
        }
        void update(int idx, int low,int high,int i,int v){
            if(high==low){
                seg[idx] = v;
                return ;
            }
            int mid = (low+high)>>1;
            if(low<=i and i<=mid){
                update(idx<<1,low,mid,i,v);
            }
            else{
                update(idx<<1|1,mid+1,high,i,v);
            }
            seg[idx] = min(seg[idx<<1],seg[idx<<1|1]);
        }
        int query(int idx, int low,int high,int l,int r){
            if(l>high || r<low) return LLONG_MAX;
            if(low>=l and high<=r){
                return seg[idx];
            }
            int mid = (low+high)>>1;
            return min(query(idx<<1,low,mid,l,r),query(idx<<1|1,mid+1,high,l,r));
        }
};

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,m; cin>>n>>m;
    vector<int> arr(n);
    for(auto& it: arr) cin>>it;
    SegmentTree st(n);
    st.build(arr,1,0,n-1);
    for(int i=0;i<m;++i){
        int type; cin>>type;
        if(type==1){
            int i,v; cin>>i>>v;
            //  change ith idx to v
            st.update(1,0,n-1,i,v);
        }
        else{
            int l,r; cin>>l>>r;
            r--;
            // get_the sum
            cout<<st.query(1,0,n-1,l,r)<<endl;
        }
    }
    return 0;
}