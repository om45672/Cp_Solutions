#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll calc(ll x, ll n, ll a, ll b) {
    // x = # of Star Mechs, y = # of Assembly Bots
    ll y = n - x;
    return x * (a + b * y) + y;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        ll n, a, b;
        cin >> n >> a >> b;

        ll ans = 0;
        if (b == 0) {
            // Assembly Bots give no bonus; each bot = 1 attack, each mech = a attack.
            // f(x) = x*a + (n-x)*1 = n + x*(a-1).
            // If a>1, maximize x => x=n; if a<1 (i.e. a=0), minimize x => x=0; if a=1, any x.
            if (a <= 1) {
                // a=0 or a=1
                ans = n;           // for a=0, best is x=0 => f=n; for a=1, f always =n
            } else {
                // a>=2
                ans = n * a;       // take all mechs
            }
        } else {
            // General b>0 case: f(x) = -b x^2 + (a + b*n - 1) x + n, a unimodal quadratic.
            // Vertex at m/(2b), where m = a + b*n - 1.
            ll m = a + b * n - 1;
            ll opt = m / (2 * b);  // floor of the real-valued maximizer

            // Collect a few candidates around opt, plus the boundaries 0 and n:
            ans = 0;
            auto check = [&](ll x){
                if (x < 0)   x = 0;
                if (x > n)   x = n;
                ans = max(ans, calc(x, n, a, b));
            };

            check(0);
            check(n);
            for (ll dx = -2; dx <= +2; dx++) {
                check(opt + dx);
            }
        }

        cout << ans << "\n";
    }
    return 0;
}
