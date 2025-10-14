#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    vector<int> v(3, 0);
    v[0] = 1;
    for(char & c : s){
        if(c == 'A'){
            swap(v[0], v[1]);
        }
        else if(c == 'B'){
            swap(v[1], v[2]);
        }
        else{
            swap(v[0], v[2]);
        }
    }
    for(int i = 0; i < 3; i++){
        if(v[i] == 1){
            cout << i + 1;
            return;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    solve();
    return 0;
}