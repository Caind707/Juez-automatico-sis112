#include "bits/stdc++.h"
#define forn(i, n) for(int i = 0; i < int(n); i++)
#define forb(i, x) for(int i = int(x.size())-1; i>=0; i--)
#define all(v) (v).begin(), (v).end()
#define pb push_back
using namespace std;
const int Longitud_de_archivo = 255;
const int Longitud_m_xima_de_l_nea = 4096;
struct Problema{
    int codigo;
    char titulo[35];
    char tema[20];
    int nivel;
    int puntos;
    char archivoIn[Longitud_de_archivo];
    char archivoOut[Longitud_de_archivo];
};
struct Estudiante{
    int codUniv;
    char nombre[35];
};
struct Envio{
    int idEnvio;
    int codUniv;
    int codigoProblema;
    char archivoCpp[Longitud_de_archivo];
    int dia;
    int mes;
    int anio;
    int veredicto;
};
//======== INGRESAR ========
int leerEntero(const char* mensaje, int min, int max);
void leerFecha(int& dia, int& mes, int& anio);
Problema leerDatosProblema(const vector<Problema>& p);
Estudiante leerDatosEstudiante(const vector<Estudiante>& e);
bool leerModificacionProblema(const vector<Problema>& p, int& idx, int& nuevoNiv, int& nuevosPts);
int confirmarBajaProblema(const vector<Problema>& p, const vector<Envio>& v);
int confirmarBajaEstudiante(const vector<Estudiante>& e);
//======== ACTUALIZAR ========
void insertarProblema(vector<Problema>& p, const Problema& nuevo);
void actualizarProblema(vector<Problema>& p, int idx, int nuevoNiv, int nuevosPts);
void borrarProblema(vector<Problema>& p, int idx);
void insertarEstudiante(vector<Estudiante>& e, const Estudiante& nuevo);
void borrarEstudiante(vector<Estudiante>& e, vector<Envio>& v, int idx);
int generarIdEnvio(const vector<Envio>& v);
void registrarEnvio(vector<Envio>& v, const Envio& nuevo);
//======== CALCULAR ========
int buscarProblema(const vector<Problema>& p, int cod);
int buscarEstudiante(const vector<Estudiante>& e, int codUniv);
int calcularPuntajeEst(const vector<Problema>& p, const vector<Envio>& v, int codUniv, int& totalEnv);
void ordenarRanking(vector<Estudiante>& eOrdenados, vector<int>& puntajes, vector<int>& totalEnvios);
void construirRanking(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v, vector<Estudiante>& eOrd, vector<int>& pts, vector<int>& totEnv);
void calcularEstadisticasNivel(const vector<Problema>& p, const vector<Envio>& v, int envNiv[3], int acNiv[3]);
//======== ARCHIVO ========
void cargarBinarios(vector<Problema>& p, vector<Estudiante>& e, vector<Envio>& v);
void guardarBinarios(const vector<Problema>& p, const vector<Estudiante>& e, const vector<Envio>& v);
void exportarBoletinTxt(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv, const int envNiv[3], const int acNiv[3]);
bool compilarCodigo(const char* archivoCpp);
void ejecutarPrograma(const char* archivoIn, const char* archivoTemp);
//======== DECIDIR ========
bool existeArchivo(const char* ruta);
bool esFechaValida(int dia, int mes, int anio);
bool tieneEnviosProblema(const vector<Envio>& v, int codProb);
bool compararSalidas(const char* fGen, const char* fEsp, int& lineaFallo);
//======== MOSTRAR ========
void mostrarProblemas(const vector<Problema>& p);
void mostrarDetalleProblema(const Problema& prob);
void mostrarEstudiantes(const vector<Estudiante>& e);
void mostrarHistorialEst(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v, int codUniv);
void mostrarRanking(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv);
void mostrarEstadisticasNivel(const int envNiv[3], const int acNiv[3]);
//======== CONTROL ========
void ejecutarMenu(vector<Problema>& p, vector<Estudiante>& e, vector<Envio>& v);
void evaluarEnvio(const vector<Problema>& p, const vector<Estudiante>& e, vector<Envio>& v);
int main(){
    vector<Problema> p;
    vector<Estudiante> e;
    vector<Envio> v;

    cargarBinarios(p, e, v);
    ejecutarMenu(p, e, v);

    return 0;
}
//======== INGRESAR ========
int leerEntero(const char* mensaje, int min, int max){
    int n;
    bool valido;

    do{
        valido = true;
        cout << mensaje;
        cin >> n;
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            valido = false;
            cout << "Debe ingresar un numero entero." <<endl;
        }
        else{
            if(n < min or n > max){
                valido = false;
                cout << "Valor fuera de rango." << endl;
            }
        }
    } while(!valido);
    return n;
}
void leerFecha(int& dia, int& mes, int& anio){
    do{
        cout << "Ingrese dia: ";
        cin >> dia;
        cout << "Ingrese mes: ";
        cin >> mes;
        cout << "Ingrese anio: ";
        cin >> anio;
        if(!esFechaValida(dia,mes,anio)){
            cout << "Fecha invalida. Intente de nuevo.\n";
        }
    }while(!esFechaValida(dia,mes,anio));
}
Problema leerDatosProblema(const vector<Problema>& p){
    Problema nuevo;
    int pos;
    do{
        cout << "Ingrese codigo: ";
        cin >> nuevo.codigo;
        pos = buscarProblema(p, nuevo.codigo);
        if(pos != -1){
            cout << "El codigo ya existe. Intente nuevamente" << endl;
        }
    }while(pos != -1);
    cout << "Ingrese titulo: ";
    cin >> ws;
    cin.getline(nuevo.titulo, 35);
    cout << "Ingrese tema: ";
    cin.getline(nuevo.tema, 20);
    nuevo.nivel = leerEntero("Ingrese nivel (1-3): ",1 ,3);
    cout << "Ingrese puntos: ";
    cin >> nuevo.puntos;
    bool arcValido;

    do{
        cout << "Ingrese archivo de entrada: ";
        cin >> ws;
        cin.getline(nuevo.archivoIn, 255);
        cout << "Ingrese archivo de salida: ";
        cin.getline(nuevo.archivoOut, 255);

        ifstream ent(nuevo.archivoIn);
        ifstream sal(nuevo.archivoOut);
        arcValido = ent.is_open() and sal.is_open(); 
        ent.close();
        sal.close();
        if(!arcValido){
            cout << "No se pudo encontrar uno o ambos archivos. Intente nuevamente." << endl;}
    }while(!arcValido);
    return nuevo;
}
Estudiante leerDatosEstudiante(const vector<Estudiante>& e){
    Estudiante nuevo;
    int pos;
    do
    {
        cout << "Ingrese codigo universitario: ";
        cin >> nuevo.codUniv;
        pos = buscarEstudiante(e, nuevo.codUniv);
        if (pos != -1){
            cout << "El codigo ya existe. Intente nuevamente." << endl;}
    }while (pos != -1);
    cout << "Ingrese nombre: ";
    cin >> ws;
    cin.getline(nuevo.nombre, 35);
    return nuevo;
}

bool leerModificacionProblema(const vector<Problema>& p, int& idx, int& nuevoNiv, int& nuevosPts, char* Ruta_entrada, char* Ruta_salida){
    int cod;
    cout << "Ingrese codigo del problema a modificar: ";
    cin >> cod;
    idx = buscarProblema(p,cod);
    if(idx == -1){
        cout << "No existe un problema con ese codigo." << endl;
        return false;
    }
    nuevoNiv = leerEntero("Ingrese nuevo nivel: ", 1, 3);
    cout << "Ingrese nuevo puntaje: ";
    cin >> nuevosPts;
    cin.ignore();
    bool Mal = true;
    while(Mal){
        cout<<"Ingrese la nueva ruta de la entrada: ";
        cin.getline(Ruta_entrada, Longitud_de_archivo);
        cout<<"Ingrese la nueva ruta de la salida: ";
        cin.getline(Ruta_salida, Longitud_de_archivo);
        ifstream Comprobar(Ruta_entrada);
        ifstream Comprobar0(Ruta_salida);
        if(!Comprobar.is_open() or !Comprobar0.is_open()) cout<<"Alguno de los archivos no existe.\n";
        else Mal = false;
        Comprobar.close();
        Comprobar0.close();
    }
    return true;
}
int confirmarBajaProblema(const vector<Problema>& p, const vector<Envio>& v){
    int cod;
    int idx;
    char resp;
    cout << "Ingrese codigo del problema a eliminar: ";
    cin >> cod;
    idx = buscarProblema(p, cod);
    if(idx == -1){
        cout << "No existe un problema con ese codigo." << endl;
        return -1;
    }
    if(tieneEnviosProblema(v, cod)){
        cout << "No se puede eliminar: el problema tiene envios registrados" << endl;
        return -1;
    }
    cout << "Esta seguro de eliminar el problema? (s/n): ";
    cin >> resp;
    if(resp == 's' or resp == 'S'){
        return idx;
    }
    return -1;
}
int confirmarBajaEstudiante(const vector<Estudiante>& e){
    int cod;
    int idx;
    char resp;
    cout << "Ingrese codigo universitario del estudiante a eliminar: ";
    cin >> cod;
    idx = buscarEstudiante(e, cod);
    if(idx == -1){
        cout << "No existe un estudiante con ese codigo." << endl;
        return -1;
    }
    cout << "Esta seguro de eliminar al estudiante? (s/n): ";
    cin >> resp;

    if(resp == 's' or resp == 'S'){
        return idx;
    }
    return -1;
}
//======== ACTUALIZAR ========
void insertarProblema(vector<Problema>& p, const Problema& nuevo){
    p.pb(nuevo);
}
void actualizarProblema(vector<Problema>& p, int idx, int nuevoNiv, int nuevosPts, char* Nueva_entrada, char* Nueva_salida){
    p[idx].nivel = nuevoNiv;
    p[idx].puntos = nuevosPts;
    strcpy(p[idx].archivoIn, Nueva_entrada);
    strcpy(p[idx].archivoOut, Nueva_salida);
}
void borrarProblema(vector<Problema>& p, int idx){
    p.erase(p.begin()+idx);
}
void insertarEstudiante(vector<Estudiante>& e, const Estudiante& nuevo){
    e.pb(nuevo);
}
void borrarEstudiante(vector<Estudiante>& e, vector<Envio>& v, int idx){
    int cod = e[idx].codUniv;
    forb(i, v){
        if(v[i].codUniv == cod){
            v.erase(v.begin() + i);
        }
    }
    e.erase(e.begin()+idx);
}
int generarIdEnvio(const vector<Envio>& v){
    if(v.empty()){
        return 1;
    }
    return v[v.size()-1].idEnvio + 1;
}
void registrarEnvio(vector<Envio>& v, const Envio& nuevo){
    v.pb(nuevo);
}
//======== CALCULAR ========
int buscarProblema(const vector<Problema>& p, int cod){
    forn(i, p.size()){if(p[i].codigo == cod)return i;}
    return -1;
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
    envNiv[0] = envNiv[1] = envNiv[2] = acNiv[0] = acNiv[1] = acNiv[2] = 0;
    map<int, int> Niveles;
    forn(i, p.size()) Niveles[p[i].codigo] = p[i].nivel - 1; //Ver el nivel de cada código.
    set< pair<int, int> > Usados; //Evita contar envíos correctos a un mismo problema de un mismo usuario más de una vez.
    for(auto Env_o_actual: v){
        if(Niveles.find(Env_o_actual.codigoProblema) == Niveles.end()) continue; //El código no es válido.
        envNiv[Niveles[Env_o_actual.codigoProblema]]++;
        if(Env_o_actual.veredicto != 1) continue;
        acNiv[Niveles[Env_o_actual.codigoProblema]] += (1 - Usados.count(make_pair(Env_o_actual.codigoProblema, Env_o_actual.codUniv)));
        Usados.insert(make_pair(Env_o_actual.codigoProblema, Env_o_actual.codUniv));
    }
}
//======== ARCHIVO ========
void cargarBinarios(vector<Problema>& p, vector<Estudiante>& e, vector<Envio>& v){
    p.clear();
    e.clear();
    v.clear();
    ifstream Entrada("problemas.dat", ios::binary);
    Problema Nuevo0;
    while(Entrada.read((char*)&Nuevo0, sizeof(Problema))) p.pb(Nuevo0);
    Entrada.close();
    Entrada.open("estudiantes.dat", ios::binary);
    Estudiante Nuevo1;
    while(Entrada.read((char*)&Nuevo1, sizeof(Estudiante))) e.pb(Nuevo1);
    Entrada.close();
    Entrada.open("envios.dat", ios::binary);
    Envio Nuevo2;
    while(Entrada.read((char*)&Nuevo2, sizeof(Envio))) v.pb(Nuevo2);
    Entrada.close();
}
void guardarBinarios(const vector<Problema>& p, const vector<Estudiante>& e, const vector<Envio>& v){
    ofstream Salida("problemas.dat", ios::binary | ios::trunc);
    for(auto& Escribible: p) Salida.write((char*)&Escribible, sizeof(Problema));
    Salida.close();
    Salida.open("estudiantes.dat", ios::binary | ios::trunc);
    for(auto& Escribible: e) Salida.write((char*)&Escribible, sizeof(Estudiante));
    Salida.close();
    Salida.open("envios.dat", ios::binary | ios::trunc);
    for(auto& Escribible: v) Salida.write((char*)&Escribible, sizeof(Envio));
    Salida.close();
}
void exportarBoletinTxt(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv, const int envNiv[3], const int acNiv[3]){
    ofstream Salida("tabla_posiciones.txt", ios::trunc);
    Salida<<"Tabla de posiciones.\n";
    Salida<<"Puesto. "<<setw(40)<<"Nombre."<<" "<<setw(8)<<"Puntaje."<<" "<<setw(8)<<"Env_os."<<"\n";
    forn(i, eOrd.size()) Salida<<setw(7)<<i + 1<<" "<<setw(40)<<eOrd[i].nombre<<" "<<setw(8)<<pts[i]<<" "<<setw(8)<<totEnv[i]<<"\n";
    Salida<<"\nEnv_os.\n";
    Salida<<"Básico: "<<envNiv[0]<<".\n";
    Salida<<"Intermedio: "<<envNiv[1]<<".\n";
    Salida<<"Avanzado: "<<envNiv[2]<<".\n\n";
    Salida<<"Env_os aceptados.\n";
    Salida<<"Básico: "<<acNiv[0]<<".\n";
    Salida<<"Intermedio: "<<acNiv[1]<<".\n";
    Salida<<"Avanzado: "<<acNiv[2]<<".\n";
    Salida.close();
}
bool compilarCodigo(const char* archivoCpp){
    string Compilar = "g++ ";
    Compilar += archivoCpp;
    Compilar += " -o Ejecutable.exe";
    return system(Compilar.c_str()) == 0;
}
void ejecutarPrograma(const char* archivoIn, const char* archivoTemp){
    string Ejecutar;
    #ifdef _WIN32
    Ejecutar = "Ejecutable.exe < ";
    #else
    Ejecutar = "./Ejecutable.exe < ";
    #endif
    Ejecutar += archivoIn;
    Ejecutar += " > ";
    Ejecutar += archivoTemp;
    //cerr<<Ejecutar<<"\n";
    system(Ejecutar.c_str());
}
//======== DECIDIR ========
bool existeArchivo(const char* ruta){
    ifstream Prueba(ruta);
    if(!Prueba.is_open()) return false;
    Prueba.close();
    return true;
}
bool esFechaValida(int dia, int mes, int anio){
    if(dia <= 0 or mes <= 0 or anio <= 0) return false;
    if(mes > 12) return false;
    if(mes == 2){
        if(dia <= 28) return true;
        if(dia > 29) return false;
        return (anio % 400 == 0) or (anio % 4 == 0 and anio % 100 != 0);
    }
    if(dia <= 30) return true;
    if(dia > 31) return false;
    return mes == 1 or mes == 3 or mes == 5 or mes == 7 or mes == 8 or mes == 10 or mes == 12;
}
bool tieneEnviosProblema(const vector<Envio>& v, int codProb){
    for(auto Buscando: v) if(Buscando.codigoProblema == codProb) return true;
    return false;
}
bool compararSalidas(const char* fGen, const char* fEsp, int& lineaFallo){
    ifstream Esperado(fEsp);
    ifstream Generado(fGen);
    vector<string> Valores_esperados, Valores_generados;
    string Cadenita;
    while(Esperado>>Cadenita) Valores_esperados.pb(Cadenita);
    while(Generado>>Cadenita) Valores_generados.pb(Cadenita);
    Esperado.close();
    Generado.close();
    if(int(Valores_esperados.size()) != int(Valores_generados.size())){
        lineaFallo = int(Valores_generados.size());
        return false;
    }
    for(lineaFallo = 0; lineaFallo < int(Valores_esperados.size()); lineaFallo++){
        if(Valores_esperados[lineaFallo] != Valores_generados[lineaFallo]){
            cerr<<"Falló. "<<Valores_esperados[lineaFallo]<<" "<<Valores_generados[lineaFallo]<<"\n";
            return false;
        }
    }
    /*vector<ifstream> Entrada(2);
    Entrada[0].open(fEsp);
    Entrada[1].open(fGen);
    char Generar[Longitud_m_xima_de_l_nea], Esperado[Longitud_m_xima_de_l_nea];
    for(lineaFallo = 1; Entrada[0].getline(Esperado, Longitud_m_xima_de_l_nea); lineaFallo++){
        Entrada[1].getline(Generar, Longitud_m_xima_de_l_nea);
        //cerr<<Generar<<" "<<Esperado<<"\n";
        
        //if(strcmp(Generar, Esperado) != 0) return false;
        //Se usa stringstream para ignorar espacios extra.
        vector<stringstream> Conversor(2);
        while(Conversor[0]<<Generar);
        while(Conversor[1]<<Esperado);
        vector<string> Comparables(2);
        while(Conversor[0]>>Comparables[0]){
            if(!(Conversor[1]>>Comparables[1])) return false;
            if(Comparables[0] != Comparables[1]) return false;
        }
    }*/
    return true;
}
//======== MOSTRAR ========
void mostrarProblemas(const vector<Problema>& p){
    cout<<"C_digo. "<<setw(35)<<"T_tulo."<<" "<<setw(11)<<"Dificultad."<<" "<<setw(8)<<"Puntaje."<<"\n";
    for(auto Mostrable: p) cout<<setw(7)<<Mostrable.codigo<<" "<<setw(35)<<Mostrable.titulo<<" "<<setw(11)<<((Mostrable.nivel == 1) ? "B_sico" : ((Mostrable.nivel == 2) ? "Intermedio" : "Avanzado"))<<" "<<setw(8)<<Mostrable.puntos<<"\n";
}
void mostrarDetalleProblema(const Problema& prob){
    cout<<"C_digo del problema: "<<prob.codigo<<"\n";
    cout<<"T_tulo del problema: "<<prob.titulo<<"\n";
    cout<<"Tema del problema: "<<prob.tema<<"\n";
    cout<<"Nivel del problema: "<<prob.nivel<<"\n";
    cout<<"Puntos del problema: "<<prob.puntos<<"\n";
    cout<<"Archivo de entrada asociado al problema: "<<prob.archivoIn<<"\n";
    cout<<"Archivo de salida asociado al problema: "<<prob.archivoOut<<"\n";
}
void mostrarEstudiantes(const vector<Estudiante>& e){
    cout<<"C_digo. Nombre.\n";
    for(auto Mostrable: e) cout<<setw(7)<<Mostrable.codUniv<<" "<<Mostrable.nombre<<"\n";
}
void mostrarHistorialEst(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v, int codUniv){
    int _ndice = buscarEstudiante(e, codUniv);
    cout<<"Historial de env_os del estudiante "<<e[_ndice].nombre<<".\n";
    cout<<"C_digo de env_o. "<<setw(12)<<"Fecha."<<" "<<setw(20)<<"C_digo de problema."<<" "<<setw(21)<<"Veredicto."<<"\n";
    for(auto Verificable: v) if(Verificable.codUniv == codUniv) cout<<setw(16)<<Verificable.idEnvio<<" "<<setw(12)<<(((int)(to_string(Verificable.dia).size()) == 1) ? ("0" + to_string(Verificable.dia)) : to_string(Verificable.dia)) + "/" + (((int)(to_string(Verificable.mes).size()) == 1) ? ("0" + to_string(Verificable.mes)) : to_string(Verificable.mes)) + "/" + to_string(Verificable.anio)<<" "<<setw(20)<<Verificable.codigoProblema<<" "<<setw(21)<<((Verificable.veredicto == 1) ? "Aceptado" : ((Verificable.veredicto == 2) ? "Respuesta incorrecta" : "Error de compilaci_n"))<<"\n";
}
void mostrarRanking(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv){
    cout<<"Tabla de posiciones.\n";
    cout<<"Puesto. "<<setw(40)<<"Nombre."<<" "<<setw(8)<<"Puntaje."<<" "<<setw(8)<<"Env_os."<<"\n";
    forn(i, eOrd.size()) cout<<setw(7)<<i + 1<<" "<<setw(40)<<eOrd[i].nombre<<" "<<setw(8)<<pts[i]<<" "<<setw(8)<<totEnv[i]<<"\n";
}
void mostrarEstadisticasNivel(const int envNiv[3], const int acNiv[3]){
    cout<<"Env_os.\n";
    cout<<"Básico: "<<envNiv[0]<<".\n";
    cout<<"Intermedio: "<<envNiv[1]<<".\n";
    cout<<"Avanzado: "<<envNiv[2]<<".\n\n";
    cout<<"Env_os aceptados.\n";
    cout<<"Básico: "<<acNiv[0]<<".\n";
    cout<<"Intermedio: "<<acNiv[1]<<".\n";
    cout<<"Avanzado: "<<acNiv[2]<<".\n";
}
//======== CONTROL ========
void ejecutarMenu(vector<Problema>& p, vector<Estudiante>& e, vector<Envio>& v){
    int opc;

    do{
        guardarBinarios(p, e, v);
        //cout<<"\033[2K\033[1F\033[2K";
        system("clear");
        cout << "===== SISTEMA JUEZ =====" << endl;
        cout << "1. Registrar ejercicio" << endl;
        cout << "2. Listar ejercicios" << endl;
        cout << "3. Buscar ejercicio" << endl;
        cout << "4. Modificar ejercicio" << endl;
        cout << "5. Eliminar ejercicio" << endl;
        cout << "6. Registrar participante" << endl;
        cout << "7. Listar participantes" << endl;
        cout << "8. Dar de baja participante" << endl;
        cout << "9. Evaluar codigo fuente" << endl;
        cout << "10. Consultar historial" << endl;
        cout << "11. Ranking de participantes" << endl;
        cout << "12. Efectividad por nivel" << endl;
        cout << "13. Exportar boletin" << endl;
        cout << "0. Salir y guardar" << endl;
        opc = leerEntero("Seleccione una opcion: ", 0, 13);
        //cout<<"\033[2K\033[1F\033[2K";
        system("clear");
        switch(opc){
            case 1:
            {
                Problema nuevo = leerDatosProblema(p);
                insertarProblema(p, nuevo);
                cout << "Problema registrado." << endl;
                break;
            }
            case 2:
                mostrarProblemas(p);
                break;
            case 3:
            {
                int cod = leerEntero("Ingrese codigo: ", 1, INT_MAX);
                int idx = buscarProblema(p, cod);
                if(idx == -1)
                    cout << "Problema no encontrado." << endl;
                else
                    mostrarDetalleProblema(p[idx]);
                break;
            }
            case 4:
            {
                int idx, nivel, puntos;
                char Nueva_entrada[Longitud_de_archivo];
                char Nueva_salida[Longitud_de_archivo];
                if(leerModificacionProblema(p, idx, nivel, puntos, Nueva_entrada, Nueva_salida))
                {
                    actualizarProblema(p, idx, nivel, puntos, Nueva_entrada, Nueva_salida);
                    cout << "Problema actualizado." << endl;
                }
                break;
            }

            case 5:
            {
                int idx = confirmarBajaProblema(p, v);
                if(idx != -1)
                {
                    borrarProblema(p, idx);
                    cout << "Problema eliminado." << endl;
                }
                break;
            }
            case 6:
            {
                Estudiante nuevo = leerDatosEstudiante(e);
                insertarEstudiante(e, nuevo);
                cout << "Participante registrado." << endl;
                break;
            }
            case 7:
                mostrarEstudiantes(e);
                break;
            case 8:
            {
                int idx = confirmarBajaEstudiante(e);
                if(idx != -1)
                {
                    borrarEstudiante(e, v, idx);
                    cout << "Participante eliminado." << endl;
                }
                break;
            }
            case 9:
                evaluarEnvio(p, e, v);
                break;
            case 10:
            {
                int cod = leerEntero("Ingrese codigo universitario: ", 1, INT_MAX);
                int idx = buscarEstudiante(e, cod);
                if(idx == -1)
                    cout << "Estudiante no encontrado." << endl;
                else
                    mostrarHistorialEst(e, p, v, cod);
                break;
            }
            case 11:
            {
                vector<Estudiante> eOrd;
                vector<int> pts, totEnv;
                construirRanking(e, p, v, eOrd, pts, totEnv);
                mostrarRanking(eOrd, pts, totEnv);
                break;
            }
            case 12:
            {
                int envNiv[3], acNiv[3];
                calcularEstadisticasNivel(p, v, envNiv, acNiv);
                mostrarEstadisticasNivel(envNiv, acNiv);
                break;
            }

            case 13:
            {
                vector<Estudiante> eOrd;
                vector<int> pts, totEnv;
                int envNiv[3], acNiv[3];
                construirRanking(e, p, v, eOrd, pts, totEnv);
                calcularEstadisticasNivel(p, v, envNiv, acNiv);
                exportarBoletinTxt(eOrd, pts, totEnv, envNiv, acNiv);
                cout << "Boletin exportado." << endl;
                break;
            }
            case 0:
                guardarBinarios(p, e, v);
                cout << "Datos guardados correctamente." << endl;
                cout << "Saliendo del sistema..." << endl;
                return;
                break;
        }
        system("pause");
    } while(opc != 0);
}
void evaluarEnvio(const vector<Problema>& p, const vector<Estudiante>& e, vector<Envio>& v){
    Envio nuevo;
    int posP, posE;
    int lineaFallo;
    cout << "Ingrese codigo universitario: ";
    cin >> nuevo.codUniv;
    posE = buscarEstudiante(e, nuevo.codUniv);
    if(posE == -1){
        cout << "Estudiante no encontrado." << endl;
        return;
    }
    cout << "Ingrese codigo del problema: ";
    cin >> nuevo.codigoProblema;
    posP = buscarProblema(p, nuevo.codigoProblema);
    if(posP == -1){
        cout << "Problema no encontrado." << endl;
        return;
    }
    cout << "Ingrese archivo cpp: ";
    cin >> ws;
    cin.getline(nuevo.archivoCpp, Longitud_de_archivo);
    if(!existeArchivo(nuevo.archivoCpp)){
        cout << "El archivo no existe." << endl;
        return;
    }
    nuevo.idEnvio = generarIdEnvio(v);
    leerFecha(nuevo.dia, nuevo.mes, nuevo.anio);
    if(!compilarCodigo(nuevo.archivoCpp)){
        nuevo.veredicto = 3;
    }else{
        cout<<"Se está evaluando el código. Si el juez tarda mucho, es posible que haya enviado el código incorrecto o su código sea muy lento.\n";
        ejecutarPrograma(p[posP].archivoIn, "salida_temp.txt");

        if(compararSalidas("salida_temp.txt", p[posP].archivoOut, lineaFallo)){
            nuevo.veredicto = 1;
        }else{
            nuevo.veredicto = 2;
            cout << "Respuesta incorrecta. Valor: " << lineaFallo << endl;
        }
    }
    registrarEnvio(v, nuevo);
    cout << "ID del envio: " << nuevo.idEnvio << endl;
    cout << "Veredicto: " << nuevo.veredicto << endl;
}