#include "bits/stdc++.h"
#define ll long long
#define mp make_pair
#define forn(i, n) for(int i = 0; i < int(n); i++)
#define all(v) (v).begin(), (v).end()
using namespace std;
struct Fracci_n{
    ll n, d;
    Fracci_n(){
        n = 0LL;
        d = 1LL;
    }
    Fracci_n(ll N){
        n = N;
        d = 1LL;
    }
    Fracci_n(ll N, ll D){
        if(D == 0LL) D = 1LL;
        ll m = __gcd(N, D);
        n = N / m;
        d = D / m;
        if(d < 0LL){
            n /= -1LL;
            d /= -1LL;
        }
    }
    Fracci_n operator+(const Fracci_n& o){
        return Fracci_n(n * o.d + d * o.n, d * o.d);
    }
    Fracci_n operator-(const Fracci_n& o){
        return Fracci_n(n * o.d - d * o.n, d * o.d);
    }
    Fracci_n operator*(const Fracci_n& o){
        return Fracci_n(n * o.n, d * o.d);
    }
    Fracci_n operator/(const Fracci_n& o){
        return Fracci_n(n * o.d, d * o.n);
    }
    long double Valor(){
        return (long double)n / (long double)d;
    }
    bool operator>(const Fracci_n& o) const{
        return n * o.d > o.n * d;
    }
    bool operator>(const ll& o) const{
        return n > o * d;
    }
    bool operator>=(const Fracci_n& o) const{
        return n * o.d >= o.n * d;
    }
    bool operator>=(const ll& o) const{
        return n >= o * d;
    }
    bool operator<(const Fracci_n& o) const{
        return n * o.d < o.n * d;
    }
    bool operator<(const ll& o) const{
        return n < o * d;
    }
    bool operator<=(const Fracci_n& o) const{
        return n * o.d <= o.n * d;
    }
    bool operator<=(const ll& o) const{
        return n <= o * d;
    }
    bool operator==(const Fracci_n& o) const{
        return n * o.d == o.n * d;
    }
    bool operator==(const ll& o) const{
        return n == o * d;
    }
    bool operator!=(const Fracci_n& o) const{
        return n * o.d != o.n * d;
    }
    bool operator!=(const ll& o) const{
        return n != o * d;
    }
};
struct Punto_2D{
    Fracci_n x, z;
    Punto_2D(){
        x = z = Fracci_n(0LL);
    }
    Punto_2D(ll X, ll Z){
        x = Fracci_n(X);
        z = Fracci_n(Z);
    }
    Punto_2D(Fracci_n X, Fracci_n Z){
        x = X;
        z = Z;
    }
    Fracci_n operator*(Punto_2D o){
        return x * o.z - o.x * z;
    }
    Punto_2D operator-(const Punto_2D& o){
        return Punto_2D(x - o.x, z - o.z);
    }
    Fracci_n M_dulo(){
        return x * x + z * z;
    }
};
struct Punto_3D{
    Fracci_n x, y, z;
    Punto_3D(){
        x = y = z = Fracci_n(0LL);
    }
    Punto_3D(ll X, ll Y, ll Z){
        x = Fracci_n(X);
        y = Fracci_n(Y);
        z = Fracci_n(Z);
    }
    Punto_2D Intersecci_n(Punto_3D& o){
        return Punto_2D(y * (o.x - x) / (y - o.y) + x, y * (o.z - z) / (y - o.y) + z);
    }
};
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    auto Inicio_t = chrono::high_resolution_clock::now();
    int n;
    cin>>n;
    ll a, b, c;
    cin>>a>>b>>c;
    Punto_3D Origen = Punto_3D(a, b, c);
    vector<Punto_3D> Puntos(n);
    forn(i, n){
        cin>>a>>b>>c;
        Puntos[i] = Punto_3D(a, b, c);
    }
    vector<Punto_2D> Usar(n);
    forn(i, n){
        Usar[i] = Origen.Intersecci_n(Puntos[i]);
        //cerr<<Usar[i].x.Valor()<<" "<<Usar[i].z.Valor()<<"\n";
    }
    auto Comienzo = min_element(all(Usar), [](const Punto_2D& a, const Punto_2D& b){
        if(a.x < b.x) return true;
        if(a.x > b.x) return false;
        return a.z < b.z;
    });
    Punto_2D Inicial = *Comienzo;
    Usar.erase(Comienzo);
    sort(all(Usar), [Inicial](const Punto_2D& a, const Punto_2D& b){
        Punto_2D A = a, B = b;
        A = A - Inicial;
        B = B - Inicial;
        Fracci_n Cruz = A * B;
        if(Cruz < 0LL) return true;
        if(Cruz > 0LL) return false;
        return A.M_dulo() < B.M_dulo();
    });
    n--;
    for(int i = n - 1; i > -1; i--){
        if((Usar[i] - Inicial) * (Usar.back() - Inicial) != 0LL){
            i++;
            reverse(Usar.begin() + i, Usar.end());
            break;
        }
    }
    vector<Punto_2D> Pol_gono(1, Inicial);
    forn(i, n){
        /*forn(j, Pol_gono.size()){
            //_rea = _rea + Pol_gono[i].x * Pol_gono[i + 1].z - Pol_gono[i + 1].x * Pol_gono[i].z;
            cerr<<Pol_gono[j].x.Valor()<<" "<<Pol_gono[j].z.Valor()<<"\n";
        }
        cerr<<"\n";*/
        while(int(Pol_gono.size()) > 1 and (Pol_gono.back() - Pol_gono[int(Pol_gono.size()) - 2]) * (Usar[i] - Pol_gono[int(Pol_gono.size()) - 2]) >= 0LL){
            Pol_gono.pop_back();
        }
        Pol_gono.push_back(Usar[i]);
    }
    Pol_gono.push_back(Pol_gono[0]);
    Fracci_n _rea = Fracci_n();
    forn(i, int(Pol_gono.size()) - 1){
        _rea = _rea + Pol_gono[i].x * Pol_gono[i + 1].z - Pol_gono[i + 1].x * Pol_gono[i].z;
        //cerr<<Pol_gono[i].x.Valor()<<" "<<Pol_gono[i].z.Valor()<<"\n";
    }
    _rea = _rea / Fracci_n(2LL);
    if(_rea.d == 1LL) cout<<abs(_rea.n)<<"\n";
    else cout<<abs(_rea.n)<<" "<<abs(_rea.d)<<"\n";
    auto Final_t = chrono::high_resolution_clock::now();
    //cerr<<chrono::duration_cast<chrono::milliseconds>(Final_t - Inicio_t).count()<<"\n";
    return 0;
}