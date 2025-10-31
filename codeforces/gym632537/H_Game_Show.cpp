#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> arr(n, 0);
    for(int i = 0; i < n; i++) cin >> arr[i];

    int res = 0, sum = 0;
    for(int & i : arr){
        sum += i;
        if(sum > res) res = sum;
    }   
    cout << res + 100 << '\n';
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}