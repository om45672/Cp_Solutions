#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MOD = 1e9 + 7;

/* ---------- fast power ---------- */
int modpow(int a, int e) {
    int r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

/* ---------- Node ---------- */
struct Node {
    int prod;              // product
    bitset<62> mask;       // prime mask
};

/* ---------- Segment Tree ---------- */
struct SegTree {
    int n;
    vector<Node> seg, lazy;
    vector<int> primes;

    SegTree(vector<int>& a) {
        n = a.size();
        seg.assign(4 * n, {1, bitset<62>()});
        lazy.assign(4 * n, {1, bitset<62>()});
        sieve();
        build(1, 1, n, a);
    }

    /* primes up to 300 */
    void sieve() {
        vector<bool> isprime(301, true);
        isprime[0] = isprime[1] = false;
        for (int i = 2; i <= 300; i++) {
            if (isprime[i]) {
                primes.push_back(i);
                for (int j = i * 2; j <= 300; j += i)
                    isprime[j] = false;
            }
        }
    }

    bitset<62> get_mask(int x) {
        bitset<62> m;
        for (int i = 0; i < (int)primes.size(); i++)
            if (x % primes[i] == 0)
                m.set(i);
        return m;
    }

    /* ---------- helpers ---------- */
    void pull(int node) {
        seg[node].prod =
            seg[node*2].prod * seg[node*2+1].prod % MOD;
        seg[node].mask =
            seg[node*2].mask | seg[node*2+1].mask;
    }

    void apply(int node, int len, const Node& v) {
        seg[node].prod =
            seg[node].prod * modpow(v.prod, len) % MOD;
        seg[node].mask |= v.mask;

        lazy[node].prod =
            lazy[node].prod * v.prod % MOD;
        lazy[node].mask |= v.mask;
    }

    void push(int node, int l, int r) {
        if (lazy[node].prod == 1 && lazy[node].mask.none()) return;
        int mid = (l + r) >> 1;
        apply(node*2, mid - l + 1, lazy[node]);
        apply(node*2+1, r - mid, lazy[node]);
        lazy[node] = {1, bitset<62>()};
    }

    /* ---------- build ---------- */
    void build(int node, int l, int r, vector<int>& a) {
        if (l == r) {
            seg[node].prod = a[l-1];
            seg[node].mask = get_mask(a[l-1]);
            return;
        }
        int mid = (l + r) >> 1;
        build(node*2, l, mid, a);
        build(node*2+1, mid+1, r, a);
        pull(node);
    }

    /* ---------- update ---------- */
    void update(int node, int l, int r, int ql, int qr, int x) {
        if (r < ql || l > qr) return;
        if (ql <= l && r <= qr) {
            Node v = {x, get_mask(x)};
            apply(node, r - l + 1, v);
            return;
        }
        push(node, l, r);
        int mid = (l + r) >> 1;
        update(node*2, l, mid, ql, qr, x);
        update(node*2+1, mid+1, r, ql, qr, x);
        pull(node);
    }

    /* ---------- query ---------- */
    Node query(int node, int l, int r, int ql, int qr) {
        if (r < ql || l > qr)
            return {1, bitset<62>()};
        if (ql <= l && r <= qr)
            return seg[node];
        push(node, l, r);
        int mid = (l + r) >> 1;
        Node L = query(node*2, l, mid, ql, qr);
        Node R = query(node*2+1, mid+1, r, ql, qr);
        return {
            L.prod * R.prod % MOD,
            L.mask | R.mask
        };
    }

    /* ---------- totient ---------- */
    int totient(const Node& res) {
        int ans = res.prod;
        for (int i = 0; i < (int)primes.size(); i++) {
            if (res.mask.test(i)) {
                ans = ans * (primes[i] - 1) % MOD;
                ans = ans * modpow(primes[i], MOD - 2) % MOD;
            }
        }
        return ans;
    }
};

/* ---------- main ---------- */
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree st(a);

    while (q--) {
        string s;
        cin >> s;
        if (s == "MULTIPLY") {
            int l, r, x;
            cin >> l >> r >> x;
            st.update(1, 1, n, l, r, x);
        } else { // TOTIENT
            int l, r;
            cin >> l >> r;
            Node res = st.query(1, 1, n, l, r);
            cout << st.totient(res) << '\n';
        }
    }
    return 0;
}
