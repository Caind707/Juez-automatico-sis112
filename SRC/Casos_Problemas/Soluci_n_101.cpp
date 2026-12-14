#include "bits/stdc++.h"
#define forn(i, n) for(int i = 0; i < int(n); i++)
using namespace std;
const long long M_dulo = 1000000007;
struct Matriz{
    int n;
    vector< vector<long long> > M;
    Matriz(){}
    Matriz(int N){
        for(int i = 1; 1; i <<= 1){
            if(i >= N){
                N = i;
                break;
            }
        }
        n = N;
        M.assign(n, vector<long long>(n, 0LL));
    }
    Matriz(vector< vector<long long> >& a){
        n = int(a.size());
        for(int i = 1; 1; i <<= 1){
            if(i >= n){
                n = i;
                break;
            }
        }
        vector<long long> Cerito(n, 0LL);
        while(int(a.size()) < n) a.push_back(Cerito);
        forn(i, n){
            if(int(a[i].size()) >= n) break;
            while(int(a[i].size()) < n) a[i].push_back(0LL);
        }
        M = a;
    }
    Matriz operator+(const Matriz& o){
        vector< vector<long long> > r(n, vector<long long>(n));
        forn(i, n) forn(j, n) r[i][j] = (M[i][j] + o.M[i][j]) % M_dulo;
        return Matriz(r);
    }
    Matriz operator-(const Matriz& o){
        vector< vector<long long> > r(n, vector<long long>(n));
        forn(i, n) forn(j, n) r[i][j] = ((M[i][j] - o.M[i][j]) % M_dulo + M_dulo) % M_dulo;
        return Matriz(r);
    }
    Matriz operator*(const Matriz& o){
        if(n == 1){
            vector< vector<long long> > r(1, vector<long long>(1, (M[0][0] * o.M[0][0]) % M_dulo));
            return Matriz(r);
        }
        if(n == 2){
            vector< vector<long long> > r(2, vector<long long>(2));
            r[0][0] = ((M[0][0] * o.M[0][0]) % M_dulo + (M[0][1] * o.M[1][0]) % M_dulo) % M_dulo;
            r[0][1] = ((M[0][0] * o.M[0][1]) % M_dulo + (M[0][1] * o.M[1][1]) % M_dulo) % M_dulo;
            r[1][0] = ((M[1][0] * o.M[0][0]) % M_dulo + (M[1][1] * o.M[1][0]) % M_dulo) % M_dulo;
            r[1][1] = ((M[1][0] * o.M[0][1]) % M_dulo + (M[1][1] * o.M[1][1]) % M_dulo) % M_dulo;
            return Matriz(r);
        }
        int n_2 = n>>1;
        vector<Matriz> a(8, Matriz(n_2));
        forn(k, 8){
            forn(i, n_2){
                forn(j, n_2){
                    if(k < 4) a[k].M[i][j] = M[i + ((k >= 2) ? n_2 : 0)][j + (k & 1) * n_2];
                    else a[k].M[i][j] = o.M[i + ((k >= 6) ? n_2 : 0)][j + (k & 1) * n_2];
                }
            }
        }
        vector<Matriz> M_(7, Matriz(n_2));
        M_[0] = (a[0] + a[3]) * (a[4] + a[7]);
        M_[1] = (a[2] + a[3]) * a[4];
        M_[2] = a[0] * (a[5] - a[7]);
        M_[3] = a[3] * (a[6] - a[4]);
        M_[4] = (a[0] + a[1]) * a[7];
        M_[5] = (a[2] - a[0]) * (a[4] + a[5]);
        M_[6] = (a[1] - a[3]) * (a[6] + a[7]);
        vector< vector<long long> > r(n, vector<long long>(n));
        vector< vector<Matriz> > Resultados(2, vector<Matriz>(2));
        Resultados[0][0] = M_[0] + M_[3] - M_[4] + M_[6];
        Resultados[0][1] = M_[2] + M_[4];
        Resultados[1][0] = M_[1] + M_[3];
        Resultados[1][1] = M_[0] - M_[1] + M_[2] + M_[5];
        forn(i, n_2){
            forn(j, n_2){
                r[i][j] = Resultados[0][0].M[i][j];
                r[i][j + n_2] = Resultados[0][1].M[i][j];
                r[i + n_2][j] = Resultados[1][0].M[i][j];
                r[i + n_2][j + n_2] = Resultados[1][1].M[i][j];
            }
        }
        return Matriz(r);
    }
};
int main(){
    //auto Inicio = chrono::high_resolution_clock::now();
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n, m, k;
    cin>>n>>m>>k;
    int N = max(n, max(m, k));
    vector< vector<long long> > a(N, vector<long long>(N, 0LL)), b(N, vector<long long>(N, 0LL));
    forn(i, n) forn(j, m) cin>>a[i][j];
    forn(i, m) forn(j, k) cin>>b[i][j];
    Matriz A(a), B(b), C = A * B;
    forn(i, n){
        forn(j, k) cout<<C.M[i][j]<<" ";
        cout<<"\n";
    }
    //auto Final = chrono::high_resolution_clock::now();
    //cerr<<chrono::duration_cast<chrono::milliseconds>(Final - Inicio).count()<<"\n";
    return 0;
}