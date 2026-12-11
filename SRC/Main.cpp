#include "bits/stdc++.h"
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

}
int calcularPuntajeEst(const vector<Problema>& p, const vector<Envio>& v, int codUniv, int& totalEnv){

}
void construirRanking(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v, vector<Estudiante>& eOrd, vector<int>& pts, vector<int>& totEnv){

}
void ordenarRanking(vector<Estudiante>& eOrdenados, vector<int>& puntajes, vector<int>& totalEnvios){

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