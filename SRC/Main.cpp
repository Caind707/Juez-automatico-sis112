#include "bits/stdc++.h"
#define forn(i, n) for(int i = 0; i < int(n); i++)
#define all(v) (v).begin(), (v).end()
#define pb push_back
using namespace std;
struct Problema{
    int codigo;
    char titulo[35];
    char tema[20];
    int nivel;
    int puntos;
    char archivoIn[25];
    char archivoOut[25];
};
struct Estudiante{
    int codUniv;
    char nombre[35];
};
struct Envio{
    int idEnvio;
    int codUniv;
    int codigoProblema;
    char archivoCpp[40];
    int dia;
    int mes;
    int anio;
    int veredicto;
};
//======== INGRESAR ========
int leerEntero(const char* mensaje, int min, int max){

}
void leerFecha(int& dia, int& mes, int& anio){

}
Problema leerDatosProblema(const vector<Problema>& p){

}
Estudiante leerDatosEstudiante(const vector<Estudiante>& e){

}
bool leerModificacionProblema(const vector<Problema>& p, int& idx, int& nuevoNiv, int& nuevosPts){

}
int confirmarBajaProblema(const vector<Problema>& p, const vector<Envio>& v){

}
int confirmarBajaEstudiante(const vector<Estudiante>& e){

}
//======== ACTUALIZAR ========
void insertarProblema(vector<Problema>& p, const Problema& nuevo){

}
void actualizarProblema(vector<Problema>& p, int idx, int nuevoNiv, int nuevosPts){

}
void borrarProblema(vector<Problema>& p, int idx){

}
void insertarEstudiante(vector<Estudiante>& e, const Estudiante& nuevo){

}
void borrarEstudiante(vector<Estudiante>& e, vector<Envio>& v, int idx){

}
int generarIdEnvio(const vector<Envio>& v){

}
void registrarEnvio(vector<Envio>& v, const Envio& nuevo){

}
//======== CALCULAR ========
int buscarProblema(const vector<Problema>& p, int cod){

}
int buscarEstudiante(const vector<Estudiante>& e, int codUniv){
    forn(i, e.size()) if(e[i].codUniv == codUniv) return i; //Busca hasta encontrar el código que coincide.
    return -1; //Retorna -1 si no lo encuentra.
}
int calcularPuntajeEst(const vector<Problema>& p, const vector<Envio>& v, int codUniv, int& totalEnv){
    int puntajeTotal = totalEnv = 0;
    set<int> Usados; //Para evitar repetidos.
    for(auto prob: p){
        if(Usados.find(prob.codigo) != Usados.end()) continue;
        bool resuelto = false;
        for(auto env: v){
            if(env.codUniv == codUniv and env.codigoProblema == prob.codigo and env.veredicto == 1){
                resuelto = true;
                break;
            }
        }
        if(resuelto){
            puntajeTotal += prob.puntos;
            Usados.insert(prob.codigo);
        }
    }
    forn(i, v.size()) totalEnv += (v[i].codUniv == codUniv) ? 1 : 0;
    return puntajeTotal;
}
void ordenarRanking(vector<Estudiante>& eOrdenados, vector<int>& puntajes, vector<int>& totalEnvios){
    int Tama_o = int(eOrdenados.size());
    vector< tuple<Estudiante, int, int> > Ordenable(Tama_o);
    forn(i, Tama_o) Ordenable[i] = make_tuple(eOrdenados[i], puntajes[i], totalEnvios[i]); //Mete los valores en un vector de tuples que se ordenará.
    sort(all(Ordenable), [](const tuple<Estudiante, int, int>& a, const tuple<Estudiante, int, int>& b){
        //Primero por puntaje.
        if(get<1>(a) > get<1>(b)) return true;
        if(get<1>(a) < get<1>(b)) return false;
        //Segundo por cantidad de envíos.
        if(get<2>(a) < get<2>(b)) return true;
        if(get<2>(a) > get<2>(b)) return false;
        //Tercero por orden alfabético.
        return strcmp(get<0>(a).nombre, get<0>(b).nombre) == -1;
    });
    forn(i, Tama_o){
        eOrdenados[i] = get<0>(Ordenable[i]);
        puntajes[i] = get<1>(Ordenable[i]);
        totalEnvios[i] = get<2>(Ordenable[i]);
    }
}
void construirRanking(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v, vector<Estudiante>& eOrd, vector<int>& pts, vector<int>& totEnv){
    //Para que los vectores tengan el tamaño correcto.
    int Tama_o = int(e.size());
    eOrd.resize(Tama_o);
    pts.resize(Tama_o);
    totEnv.resize(Tama_o);
    forn(i, Tama_o){
        //Asignar valores.
        eOrd[i] = e[i];
        pts[i] = calcularPuntajeEst(p, v, e[i].codUniv, totEnv[i]);
    }
    ordenarRanking(eOrd, pts, totEnv); //Ordenar los vectores.
}
void calcularEstadisticasNivel(const vector<Problema>& p, const vector<Envio>& v, int envNiv[3], int acNiv[3]){
    
}
//======== ARCHIVO ========
void cargarBinarios(vector<Problema>& p, vector<Estudiante>& e, vector<Envio>& v){

}
void guardarBinarios(const vector<Problema>& p, const vector<Estudiante>& e, const vector<Envio>& v){

}
void exportarBoletinTxt(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv, const int envNiv[3], const int acNiv[3]){
    
}
bool compilarCodigo(const char* archivoCpp){

}
void ejecutarPrograma(const char* archivoIn, const char* archivoTemp){

}
//======== DECIDIR ========
bool existeArchivo(const char* ruta){

}
bool esFechaValida(int dia, int mes, int anio){

}
bool tieneEnviosProblema(const vector<Envio>& v, int codProb){

}
bool compararSalidas(const char* fGen, const char* fEsp, int& lineaFallo){

}
//======== MOSTRAR ========
void mostrarProblemas(const vector<Problema>& p){

}
void mostrarDetalleProblema(const Problema& prob){

}
void mostrarEstudiantes(const vector<Estudiante>& e){

}
void mostrarHistorialEst(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v){

}
void mostrarRanking(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv){

}
void mostrarEstadisticasNivel(const int envNiv[3], const int acNiv[3]){

}
//======== CONTROL ========
void ejecutarMenu(vector<Problema>& p, vector<Estudiante>& e, vector<Envio>& v){

}
void evaluarEnvio(const vector<Problema>& p, const vector<Estudiante>& e, vector<Envio>& v){

}
int main(){

    return 0;
}