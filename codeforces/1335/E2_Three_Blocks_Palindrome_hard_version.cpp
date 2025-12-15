#include<bits/stdc++.h>
using namespace std;
#define int long long
struct PersistentModeSegTree {
    struct Node {
        int mx;          // max frequency
        int val;         // value index achieving mx
        Node *l, *r;
        Node(int _mx=0, int _val=0, Node* _l=nullptr, Node* _r=nullptr)
            : mx(_mx), val(_val), l(_l), r(_r) {}
    };

    int n, M;
    vector<int> comp;          // decompression
    vector<Node*> root;        // prefix versions
    Node* EMPTY;

    // ----- constructor -----
    PersistentModeSegTree(const vector<int>& arr) {
        n = arr.size();
        comp = arr;
        sort(comp.begin(), comp.end());
        comp.erase(unique(comp.begin(), comp.end()), comp.end());
        M = comp.size();

        vector<int> a = arr;
        for (int& x : a)
            x = lower_bound(comp.begin(), comp.end(), x) - comp.begin() + 1;

        EMPTY = new Node();
        EMPTY->l = EMPTY->r = EMPTY;

        root.resize(n + 1);
        root[0] = build(1, M);

        for (int i = 1; i <= n; i++)
            root[i] = update(root[i - 1], 1, M, a[i - 1]);
    }

    // ----- build empty tree -----
    Node* build(int tl, int tr) {
        if (tl == tr) return new Node(0, tl, EMPTY, EMPTY);
        int tm = (tl + tr) >> 1;
        return new Node(0, tl, build(tl, tm), build(tm + 1, tr));
    }

    // ----- update position -----
    Node* update(Node* prev, int tl, int tr, int pos) {
        if (tl == tr)
            return new Node(prev->mx + 1, tl, EMPTY, EMPTY);

        int tm = (tl + tr) >> 1;
        Node *nl = prev->l, *nr = prev->r;
        if (pos <= tm) nl = update(prev->l, tl, tm, pos);
        else nr = update(prev->r, tm + 1, tr, pos);

        if (nl->mx >= nr->mx)
            return new Node(nl->mx, nl->val, nl, nr);
        else
            return new Node(nr->mx, nr->val, nl, nr);
    }

    // ----- internal query -----
    Node queryNode(Node* R, Node* L, int tl, int tr) {
        if (tl == tr)
            return Node(R->mx - L->mx, tl);

        int tm = (tl + tr) >> 1;
        Node left = queryNode(R->l, L->l, tl, tm);
        Node right = queryNode(R->r, L->r, tm + 1, tr);

        return (left.mx >= right.mx ? left : right);
    }

    // ----- public query -----
    // returns {element, frequency}
    pair<int,int> query(int l, int r) {
        Node res = queryNode(root[r], root[l - 1], 1, M);
        return { comp[res.val - 1], res.mx };
    }
};
int n; 
vector<int> a;
vector<vector<int>> adj;
void solve(){
    cin>>n;
    a.resize(n);
    int maxi= 0;
    for(int i=0;i<n;++i){
        cin>>a[i];
        maxi = max(maxi,a[i]);
    }
    PersistentModeSegTree st(a);
    adj.assign(maxi+1,{});
    for(int i=0;i<n;++i){
        adj[a[i]].push_back(i);
    }
    int ans = 0;
    for(auto& vec: adj){
        if(vec.empty()) continue;
        ans = max((int)vec.size(),ans);
        int sz = vec.size();
        int i = 0,j=sz-1;
        while(i<j){
            int x=i+1;
            int y =0;
            if(vec[i]+1<vec[j]){
                y = st.query(vec[i]+2,vec[j]).second;
            }
            ans = max(ans,2*x+y);
            i++,j--;
        }
    }
    cout<<ans<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}