#include<bits/stdc++.h>
using namespace std;
#define int long long

// Problem Statement
/*
    
*/
 
// Small Observatins
/*
    number of palindromic subarrays in the resulting array is minimized

    ->
        [.  n    ]|[  k.  ]


        if there is an value not in a.

            x

         a  l | x !l 1 2 3 ...


         But if all n elements are a permutation..
            all values are present..

            a | pref[a]

            if there is a palindrome.

                    l.            l

                    1 2 3 1 2 3
                    if n > 2

*/
 
 
 
/*

*/
 
 
// Claims on algo 
/*  
    
 
*/


void solve(){
    int n, k; cin >> n >> k;
    vector<int> came(n + 1, 0);

    int a[n];
    for (int i = 0; i < n; i++){
        cin >> a[i];
        came[a[i]] = 1;
    }

    int x = 0;
    for (int i = 1; i <= n; i++){
        if (came[i] == 0) x = i;
    }

    if (x == 0){
        for (int i = 0; i < k; i++) cout << a[i] << ' ';
        cout << '\n';
    }
    else{
        //.  l | x | !l
        cout << x << ' ';
        k--;
        vector<int> used(n + 1, 0);
        used[x] = 1;

        if (k == 0){
            cout << '\n';
            return;
        }

        for (int i = 1; i <= n; i++) if (!used[i] && i != a[n - 1]){
            cout << i << ' ';
            used[i] = 1;
            k--;
            break;
        }

        for (int i = 1; i <= n; i++){
            if (!used[i] && k > 0){
                cout << i << ' ';
                k--;
            }
        }
        cout << '\n';
    }

}

int32_t main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
 
    int t; cin >> t;
    while (t--) solve();
}
 
// Golden Rules
/*
    Solutions are simple.
 
    Proofs are simple.
 
    Implementations are simple.
*/
