#include <bits/stdc++.h>
using namespace std;

#define int long long
const double EPS = 1e-6;

double v;

using T = tuple<int,int,int>;
map<T,double> memo;

T key(double c,double m,double p){
    return {
        (int)(c * 100000 + 0.5),
        (int)(m * 100000 + 0.5),
        (int)(p * 100000 + 0.5)
    };
}

double f(double c,double m,double p){
    T k = key(c,m,p);
    if(memo.count(k)) return memo[k];

    double ans = 1.0;
    if(m > EPS){
        double take = (m > v) ? v : m;
        double newm = (m > v) ? (m - v) : 0.0;
        double newc = c, newp = p;
        if(c > EPS) {
            newc += take / 2.0;
            newp += take / 2.0;
        } else {
            newp += take;
        }
        ans += m * f(newc, newm, newp);
    }
    if(c > EPS){
        double take = (c > v) ? v : c;
        double newc = (c > v) ? (c - v) : 0.0;
        double newm = m, newp = p;
        if(m > EPS) {
            newm += take / 2.0;
            newp += take / 2.0;
        } else {
            newp += take;
        }
        ans += c * f(newc, newm, newp);
    }
    return memo[k] = ans;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; 
    cin >> t;
    while(t--){
        memo.clear();
        double c,m,p;
        cin >> c >> m >> p >> v;
        cout << fixed << setprecision(6) << f(c,m,p)<<endl;
    }
}