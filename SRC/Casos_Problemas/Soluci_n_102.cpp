#include "bits/stdc++.h"
using namespace std;
int main(){
    //auto Inicio = chrono::high_resolution_clock::now();
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n;
    cin>>n;
    while(n--){
        int v;
        cin>>v;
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