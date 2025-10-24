#include<bits/stdc++.h>
using namespace std;
#define int long long

// Problem Statement
/*
    
*/
 
// Small Observatins
/*
    operatoin :

        u give some bits..
            only if all of them are zero, it gives 0..

            if any of them is active, it gives 1..


        Always look for valuable information queries ok !!..

        some element will have all 111ss


        Do u find all values. < n ??

            Divide and Conquer 
                O(n), discard other half..

                u can do this..

*/
 
 
 
/*

*/
 
 
// Claims on algo 
/*  
    00000000
    00000001 ---
    00000010 ----
    00000011
    00000100




    if 

 
*/

int ans = 0;

void fun(vector<int> I, vector<int> V, int j){
    if (V.size() == 1){
        ans = V[0];
        return;
    } 
    vector<int> I0, I1, V0, V1;
    for (int i : I){
        cout << "? " << i << ' ' << (1 << j) << endl;
        int vi; cin >> vi;
        if (vi){
            I1.push_back(i);
        }
        else I0.push_back(i);
    }

    for (int v : V){
        if (v & (1 << j)){
            V1.push_back(v);
        }
        else{
            V0.push_back(v);
        }
    }

    if (V0.size() != I0.size()){
        fun(I0, V0, j + 1);
        return;
    }

    fun(I1, V1, j + 1);

    return;

}


void solve(){
    ans = 0;
    int n; cin >> n;
    vector<int> I, V;
    for (int i = 1; i <= n - 1; i++){
        I.push_back(i);
        V.push_back(i);
    }
    V.push_back(n);

    fun(I, V, 0);

    cout << "! " << ans << endl;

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
