#include <bits/stdc++.h>
using namespace std;

// ╭──────────────────────────────╮
// │         MACROS ZONE         │
// ╰──────────────────────────────╯
#define int long long
#define all(v) (v).begin(), (v).end()
#define pb push_back
#define fr(i,n) for(int i = 0; i < n; ++i)
#define fr1(i,n) for(int i = 1; i <= n; ++i)
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define endl '\n'

// ╭──────────────────────────────╮
// │       DEBUG MACRO ZONE       │
// ╰──────────────────────────────╯
void _print(int x) { cerr << x; }
void _print(char x) { cerr << x; }
void _print(const string &x) { cerr << x; }
void _print(bool x) { cerr << x; }
template<typename A, typename B>
void _print(const pair<A,B>& p) {
    cerr << '{'; _print(p.first); cerr << ','; _print(p.second); cerr << '}';
}
template<typename T>
void _print(const T& container) {
    cerr << '{';
    bool first = true;
    for (auto &v : container) {
        if (!first) cerr << ", ";
        first = false;
        _print(v);
    }
    cerr << '}';
}
void _deb() { cerr << ']' << endl; }
template<typename T, typename... Args>
void _deb(T t, Args... args) {
    _print(t);
    if(sizeof...(args)) cerr << ", ";
    _deb(args...);
}
#define dbg(...) cerr << "[" << #__VA_ARGS__ << "] = [", _deb(__VA_ARGS__)

// ╭──────────────────────────────╮
// │         CONSTANTS            │
// ╰──────────────────────────────╯
const int INF = 1e18;
const int MOD = 1e9 + 7;
const int MAXN = 2e5 + 5;
const string BOSS = "Abhay";


// ╭──────────────────────────────╮
// │         SOLVER ZONE          │
// ╰──────────────────────────────╯

void AbhaySolve() {
    int n,m;
    cin>>n>>m;
    vector<int> a(n);
    fr(i,n) cin>>a[i];

    auto get = [&](int ht)->int{
        priority_queue<int> pq;
        for(int i = 0; i<n; i++){
            long long cur = a[i];
            int steps = 0;
            long long best = INF;
            while(cur > 0){
                long long cost = steps + llabs(cur - ht);
                if(cost < best) best = cost;
                cur /= 2;
                steps++;
            }
            pq.push((int)best);
            if((int)pq.size() > (n - m)) pq.pop(); 
        }

        long long res = 0;
        while(!pq.empty()){
            res += pq.top();
            pq.pop();
        }
        return (int)res;
    };

    int ans = INF;
    for(int i = 0; i<n; i++){
        int ht = a[i];
        while(ht > 0){
            ans = min(ans, get(ht));
            ht /= 2;
        }
    }
    cout<<ans<<endl;
}

// ╭──────────────────────────────╮
// │             MAIN             │
// ╰──────────────────────────────╯
int32_t main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) AbhaySolve();
    return 0;
}
