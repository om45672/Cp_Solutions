#include<bits/stdc++.h>
using namespace std;
#define int long long
#define yes  cout<<"Yes\n"
#define no cout<<"No\n"
class SegmentTree {
public:
	struct Node {
		vector<long long> charCount; 
		long long distinctCount;
		Node() {
			charCount.assign(26, 0);
			distinctCount = 0;
		}
		Node(long long charIndex) {
			charCount.assign(26, 0);
			charCount[charIndex] = 1;
			distinctCount = 1;
		}
		void merge(const Node &left, const Node &right) {
			distinctCount = 0;
			for (int i = 0; i < 26; ++i) {
				charCount[i] = left.charCount[i] + right.charCount[i];
				if (charCount[i] > 0)
					++distinctCount;
			}
		}
	};

	vector<Node> tree;
	vector<long long> data;
	long long size;
	SegmentTree(const vector<long long> &input) {
		size = input.size();
		data = input;
		tree.resize(4 * size, Node());
		build(0, size - 1, 1);
	}
	void build(long long start, long long end, long long index) {
		if (start == end) {
			tree[index] = Node(data[start]);
			return;
		}
		long long mid = (start + end) / 2;
		build(start, mid, 2 * index);
		build(mid + 1, end, 2 * index + 1);
		tree[index].merge(tree[2 * index], tree[2 * index + 1]);
	}
	Node query(long long start, long long end, long long left, long long right, long long index) {
		if (start > right || end < left) {
			return Node();
		}
		if (start >= left && end <= right) {
			return tree[index];
		}
		long long mid = (start + end) / 2;
		Node leftResult = query(start, mid, left, right, 2 * index);
		Node rightResult = query(mid + 1, end, left, right, 2 * index + 1);
		Node result;
		result.merge(leftResult, rightResult);
		return result;
	}
	Node query(long long left, long long right) {
		return query(0, size - 1, left, right, 1);
	}
};
void solve(){
    string s; cin>>s;
    int n = s.size();
    vector<int> idx(n);
    for(int i=0;i<n;++i){
        idx[i] = s[i]-'a';
    }
    SegmentTree st(idx);
    int q; cin>>q;
    while(q--){
        int l,r; cin>>l>>r;
        --l,--r;
        if(l==r){
            yes;
            continue;
        }
        int dist = st.query(l,r).distinctCount;
        if(dist==1){
           no;
        }
        else if(dist>2){
           yes;
        }
        else{
            if(s[l]==s[r]) no;
            else yes;
        }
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