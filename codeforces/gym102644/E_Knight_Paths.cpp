#include<bits/stdc++.h>
using namespace std;
#define int unsigned int
#define rep(i,a,b) for(int i=a;i<=b;++i)

struct Matrix{
    int n,m;
    vector<vector<int>> mat;
    Matrix(int n,int m): n(n), m(m), mat(n,vector<int>(m,0)){}

    static Matrix identity(int n){
        Matrix I(n,n);
        rep(i,0,n-1) I.mat[i][i] = 1;
        return I;
    }

    Matrix operator*(const Matrix& other) const{
        assert(m==other.n);
        Matrix product(n,other.m);
        rep(i,0,n-1) rep(j,0,other.m-1) rep(k,0,m-1)
            product.mat[i][j] = product.mat[i][j] + mat[i][k] * other.mat[k][j];
        return product;
    }

    Matrix pow(int expo) const {
        assert(n==m);
        Matrix res = identity(n);
        Matrix base = *this;
        while(expo){
            if(expo & 1) res = res * base;
            base = base * base;
            expo >>= 1;
        }
        return res;
    }
};

// Usage Example:
// int main() {
//     Matrix A(2, 2);
//     A.mat = {{1, 1}, {1, 0}};
//     int n = 10;
//     Matrix B = A.pow(n);
//     rep(i,0,1){ rep(j,0,1) cout << B.mat[i][j] << ' '; cout << endl; }
// }
bool inside(signed nr, signed nc){
    if(nr>=0 and nr<8 and nc>=0 and nc<8) return 1;
    return 0;
}
signed main(){
    int k; cin>>k;
    k++;
    Matrix Single(65,65);
    rep(row,0,7){
        rep(col,0,7){
            for(signed dr: {-2,-1,1,2}){
                for(signed dc: {-2,-1,1,2}){
                    if(abs(dr)!=abs(dc)){
                        signed nr = row+dr;
                        signed nc = col+dc;
                        if(inside(nr,nc)){
                            Single.mat[8*row+col][8*nr+nc] = 1;
                        }
                    }
                }
            }
        }
    }
    rep(i,0,64){
        Single.mat[i][64] = 1;
    }
    Matrix total = Single.pow(k);
    cout<<total.mat[0][64]<<endl;
    return 0;
}