#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n; cin >> n;
    vector<int> arr(n, 0);
    for(int i = 0; i < n; i++) cin >> arr[i];
    
    vector<int> posn(n + 1, -1);
    for(int i = 0; i < n; i++) posn[arr[i]] = i;
    vector<pair<int, int>> edges;
    int j = n;
    int lowFound = arr[0], highestRight = -1;
    while(j >= arr[0]){
        if(j != arr[0])
        edges.push_back({arr[0], j});
        highestRight = max(highestRight, posn[j]);
        j--;
    }

    for(int i = 1; i < n; i++){
        if(arr[i] < lowFound){
            if(highestRight > i){
                edges.push_back({arr[i], arr[highestRight]});
                while(j >= arr[i]){
                    if(j != arr[i])
                    edges.push_back({arr[i], j});
                    highestRight = max(highestRight, posn[j]);
                    j--;
                }
                lowFound = arr[i];

            }
            else{
                cout <<"No\n";
                return;
            }
        }
    }
    cout << "Yes\n";
    for(auto & [u, v] : edges) cout << u << " " << v << '\n';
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