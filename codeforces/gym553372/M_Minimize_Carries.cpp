#include <bits/stdc++.h>
using namespace std;
#define int long long
void solve() {
    int n; cin >> n;
    vector<int> arr(n, 0);
    for(int i = 0; i < n; i++) cin >> arr[i];
    int res = 0, carry = 0;
    int sum = 0, Pow10 = 1;
    for(int& i : arr){
        Pow10 = 1;
        int temp = 0;
        while(sum + i + carry){
            int a = sum % 10;
            int b = i % 10;
            temp += Pow10 * ((a + b + carry) % 10);
            carry = (a + b + carry) / 10;
            res += carry;
            Pow10 *= 10;
            sum/= 10;
            i /= 10;
        }
        sum = temp;
    }
    cout << res << '\n';
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}