#include "bits/stdc++.h"
using namespace std;
int main(){
    //auto Inicio = chrono::high_resolution_clock::now();
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    //cerr<<"Ejecutando.\n";
    int n;
    cin>>n;
    //cerr<<"N: "<<n<<"\n";
    //int c = 0;
    while(n--){
        int v;
        cin>>v;
        //c++;
        //if(c <= 8) cerr<<v<<"\n";
        bool Bien = 1;
        for(int i = 2; i * i <= v; i++){
            if(v % i == 0){
                Bien = 0;
                break;
            }
        }
        if(Bien) cout<<"Primo.\n";
        else cout<<"No primo.\n";
    }
    //auto Final = chrono::high_resolution_clock::now();
    //cerr<<chrono::duration_cast<chrono::milliseconds>(Final - Inicio).count();
    return 0;
}