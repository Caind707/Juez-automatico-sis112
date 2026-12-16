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
    bool Activo;
};
struct Estudiante{
    int codUniv;
    char nombre[35];
    bool Activo;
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
    bool Activo;
};
//======== INGRESAR ========
int leerEntero(const char* mensaje, int min, int max);
void leerFecha(int& dia, int& mes, int& anio);
Problema leerDatosProblema(const vector<Problema>& p);
Estudiante leerDatosEstudiante(const vector<Estudiante>& e);
bool leerModificacionProblema(const vector<Problema>& p, int& idx, int& nuevoNiv, int& nuevosPts, char* Ruta_entrada, char* Ruta_salida);
int confirmarBajaProblema(const vector<Problema>& p);
int confirmarBajaEstudiante(const vector<Estudiante>& e);
int confirmarReactivacionProblema(const vector<Problema>& p);
//======== ACTUALIZAR ========
void insertarProblema(vector<Problema>& p, const Problema& nuevo);
void actualizarProblema(vector<Problema>& p, int idx, int nuevoNiv, int nuevosPts, char* Nueva_entrada, char* Nueva_salida);
void desactivarProblema(vector<Problema>& p, int idx);
void insertarEstudiante(vector<Estudiante>& e, const Estudiante& nuevo);
void desactivarEstudiante(vector<Estudiante>& e, vector<Envio>& v, int idx);
void Reactivar_estudiante(vector<Estudiante>& e, vector<Envio>& v, int ID);
void reactivarProblema(vector<Problema>& p, int idx);
void registrarEnvio(vector<Envio>& v, const Envio& nuevo);
//======== CALCULAR ========
template<typename T>
int generarId(const vector<T>& v);
int buscarProblema(const vector<Problema>& p, int cod);
int buscarEstudiante(const vector<Estudiante>& e, int codUniv);
int buscarProblemaInactivo(const vector<Problema>& p, int cod);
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
bool compararSalidas(const char* fGen, const char* fEsp, int& valorFallo);
//======== MOSTRAR ========
void mostrarProblemas(const vector<Problema>& p);
void mostrarDetalleProblema(const Problema& prob);
void mostrarEstudiantes(const vector<Estudiante>& e);
void mostrarHistorialEst(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v, int codUniv);
void mostrarRanking(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv);
void mostrarEstadisticasNivel(const int envNiv[3], const int acNiv[3]);
void mostrarEstudiantesInactivos(const vector<Estudiante>& e);
void mostrarProblemasInactivos(const vector<Problema>& p);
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
    nuevo.codigo = generarId<Problema>(p);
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
    nuevo.codUniv = generarId<Estudiante>(e);
    cout << "Ingrese nombre: ";
    cin >> ws;
    cin.getline(nuevo.nombre, 35);
    return nuevo;
}

bool leerModificacionProblema(const vector<Problema>& p, int& idx, int& nuevoNiv, int& nuevosPts, char* Ruta_entrada, char* Ruta_salida){
    int cod;
    cout << "Ingrese codigo del problema a modificar: ";
    cin >> cod;
    idx = buscarProblema(p, cod);
    if(idx == -1){
        cout << "No existe un problema con ese codigo." << endl;
        return false;
    }

    nuevoNiv = p[idx].nivel;
    nuevosPts = p[idx].puntos;
    strcpy(Ruta_entrada, p[idx].archivoIn);
    strcpy(Ruta_salida, p[idx].archivoOut);

    cout << "\n--- Datos actuales de: " << p[idx].titulo << " ---" << endl;
    cout << "1. Nivel: " << p[idx].nivel << endl;
    cout << "2. Puntaje: " << p[idx].puntos << endl;
    cout << "3. Archivo de entrada: " << p[idx].archivoIn << endl;
    cout << "4. Archivo de salida: " << p[idx].archivoOut << endl;
    cout << "5. Modificar todo" << endl;
    cout << "0. Cancelar" << endl;
    int opcMod = leerEntero("¿Que parte desea modificar?: ", 0, 5);

    switch(opcMod){
        case 0:
            return false;
        case 1:
            nuevoNiv = leerEntero("Ingrese nuevo nivel (1-3): ", 1, 3);
            break;
        case 2:
            cout << "Ingrese nuevo puntaje: ";
            cin >> nuevosPts;
            break;
        case 3:
        {
            cin >> ws;
            bool Mal = true;
            while(Mal){
                cout << "Ingrese la nueva ruta de la entrada (ej. Casos/in1.txt): ";
                cin.getline(Ruta_entrada, Longitud_de_archivo);
                if(!existeArchivo(Ruta_entrada)) cout << "El archivo de entrada no existe.\n";
                else Mal = false;
            }
            break;
        }
        case 4:
        {
            cin >> ws;
            bool Mal = true;
            while(Mal){
                cout << "Ingrese la nueva ruta de la salida (ej. Casos/out1.txt): ";
                cin.getline(Ruta_salida, Longitud_de_archivo);
                if(!existeArchivo(Ruta_salida)) cout << "El archivo de salida no existe.\n";
                else Mal = false;
            }
            break;
        }
        case 5:
        {
            nuevoNiv = leerEntero("Ingrese nuevo nivel (1-3): ", 1, 3);
            cout << "Ingrese nuevo puntaje: ";
            cin >> nuevosPts;
            cin >> ws;
            bool Mal = true;
            while(Mal){
                cout << "Ingrese la nueva ruta de la entrada (ej. Casos/in1.txt): ";
                cin.getline(Ruta_entrada, Longitud_de_archivo);
                cout << "Ingrese la nueva ruta de la salida (ej. Casos/out1.txt): ";
                cin.getline(Ruta_salida, Longitud_de_archivo);
                if(!existeArchivo(Ruta_entrada) or !existeArchivo(Ruta_salida))
                    cout << "Alguno de los archivos no existe.\n";
                else
                    Mal = false;
            }
            break;
        }
    }
    return true;
}
int confirmarBajaProblema(const vector<Problema>& p){
    int cod;
    int idx;
    char resp;
    cout << "Ingrese codigo del problema a desactivar: ";
    cin >> cod;
    idx = buscarProblema(p, cod);
    if(idx == -1){
        cout << "No existe un problema con ese codigo." << endl;
        return -1;
    }
    cout<<"Problema: "<<p[idx].titulo<<".\n";
    cout << "¿Esta seguro de desactivar el problema? (S/N): ";
    cin >> resp;
    if(resp == 's' or resp == 'S'){
        return idx;
    } else cout<<"No se desactiv_ el problema.\n";
    return -1;
}
int confirmarBajaEstudiante(const vector<Estudiante>& e){
    int cod;
    int idx;
    char resp;
    cout << "Ingrese codigo universitario del estudiante a desactivar: ";
    cin >> cod;
    idx = buscarEstudiante(e, cod);
    if(idx == -1){
        cout << "No existe un estudiante con ese codigo." << endl;
        return -1;
    }
    cout<<"Estudiante: "<<e[idx].nombre<<".\n";
    cout << "¿Esta seguro de desactivar al estudiante? (S/N): ";
    cin >> resp;

    if(resp == 's' or resp == 'S'){
        return idx;
    } else cout<<"No se desactiv_ al estudiante.\n";
    return -1;
}

int confirmarReactivacionProblema(const vector<Problema>& p){
    int cod;
    int idx;
    char resp;
    cout << "Ingrese codigo del problema a reactivar: ";
    cin >> cod;
    idx = buscarProblemaInactivo(p, cod);
    if(idx == -1){
        cout << "No existe un problema desactivado con ese codigo." << endl;
        return -1;
    }
    cout<<"Problema: "<<p[idx].titulo<<".\n";
    cout << "¿Esta seguro de reactivar el problema? (S/N): ";
    cin >> resp;
    if(resp == 's' or resp == 'S'){
        return idx;
    }
    return -1;
}

//======== ACTUALIZAR ========
void insertarProblema(vector<Problema>& p, Problema& nuevo){
    nuevo.Activo = true;
    p.pb(nuevo);
}
void actualizarProblema(vector<Problema>& p, int idx, int nuevoNiv, int nuevosPts, char* Nueva_entrada, char* Nueva_salida){
    p[idx].nivel = nuevoNiv;
    p[idx].puntos = nuevosPts;
    strcpy(p[idx].archivoIn, Nueva_entrada);
    strcpy(p[idx].archivoOut, Nueva_salida);
}
void desactivarProblema(vector<Problema>& p, int idx){
    p[idx].Activo = false;
}
void insertarEstudiante(vector<Estudiante>& e, Estudiante& nuevo){
    nuevo.Activo = true;
    e.pb(nuevo);
}
void desactivarEstudiante(vector<Estudiante>& e, vector<Envio>& v, int idx){
    int cod = e[idx].codUniv;
    forb(i, v){
        if(v[i].codUniv == cod){
            v[i].Activo = false;
        }
    }
    e[idx].Activo = false;
}
void reactivarProblema(vector<Problema>& p, int idx){
    p[idx].Activo = true;
}

void registrarEnvio(vector<Envio>& v, Envio& nuevo){
    nuevo.Activo = true;
    v.pb(nuevo);
}
void Modificar_nombre(vector<Estudiante>& e, int _ndice){
    cin.ignore();
    cout<<"Estudiante: "<<e[_ndice].nombre<<".\nIngrese el nuevo nombre.\n";
    cin.getline(e[_ndice].nombre, 35);
    cout<<"Se modificó el nombre.\n";
}

//======== CALCULAR ========
template<typename T>
int generarId(const vector<T>& v){
    return int(v.size());
}
int buscarProblema(const vector<Problema>& p, int cod){
    forn(i, p.size()){if(p[i].codigo == cod and p[i].Activo)return i;}
    return -1;
}
void Reactivar_estudiante(vector<Estudiante>& e, vector<Envio>& v, int ID){
    forn(i, e.size()){
        if(e[i].codUniv == ID){
            if(e[i].Activo){
                cout<<"El estudiante est_ activo.\n";
                return;
            }
            e[i].Activo = true;
            forn(j, v.size()){
                if(v[j].codUniv == ID){
                    v[j].Activo = true;
                }
            }
            cout<<"Se reactivó al estudiante y a sus env_os.\n";
            return;
        }
    }
    cout<<"No se encontr_ al estudiante.";
}
int buscarEstudiante(const vector<Estudiante>& e, int codUniv){
    forn(i, e.size()) if(e[i].codUniv == codUniv and e[i].Activo) return i; //Busca hasta encontrar el código que coincide.
    return -1; //Retorna -1 si no lo encuentra.
}
int buscarProblemaInactivo(const vector<Problema>& p, int cod){
    forn(i, p.size()){
        if(p[i].codigo == cod and !p[i].Activo) return i;
    }
    return -1;
}
int calcularPuntajeEst(const vector<Problema>& p, const vector<Envio>& v, int codUniv, int& totalEnv){
    int puntajeTotal = totalEnv = 0;
    set<int> Usados; //Para evitar repetidos.
    for(auto prob: p){
        if(Usados.find(prob.codigo) != Usados.end()) continue; //Código repetido.
        if(!prob.Activo) continue; //Problema inactivo.
        bool resuelto = false;
        for(auto env: v){
            if(env.codUniv == codUniv and env.codigoProblema == prob.codigo and env.veredicto == 1 and env.Activo){
                resuelto = true;
                break;
            }
        }
        if(resuelto){
            totalEnv = 1;
            puntajeTotal += prob.puntos;
            Usados.insert(prob.codigo);
        }
    }
    forn(i, v.size()) totalEnv += (v[i].codUniv == codUniv and v[i].veredicto != 1) ? 1 : 0;
    return puntajeTotal;
}
void ordenarRanking(vector<Estudiante>& eOrdenados, vector<int>& puntajes, vector<int>& totalEnvios){
    int Tama_o = int(eOrdenados.size());
    vector< tuple<Estudiante, int, int> > Ordenable(Tama_o);
    forn(i, Tama_o) Ordenable[i] = make_tuple(eOrdenados[i], puntajes[i], totalEnvios[i]); //Mete los valores en un vector de tuples que se ordenará.
    sort(all(Ordenable), [](const tuple<Estudiante, int, int>& a, const tuple<Estudiante, int, int>& b){
        //Activo.
        if(get<0>(a).Activo and !get<0>(b).Activo) return true;
        if(!get<0>(a).Activo and get<0>(b).Activo) return false;
        //Puntaje.
        if(get<1>(a) > get<1>(b)) return true;
        if(get<1>(a) < get<1>(b)) return false;
        //Cantidad de envíos.
        if(get<2>(a) < get<2>(b)) return true;
        if(get<2>(a) > get<2>(b)) return false;
        //Orden alfabético.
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
        pts[i] = 0;
        if(!e[i].Activo) continue;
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
        if(!Env_o_actual.Activo) continue; //Envío inactivo;
        if(buscarProblemaInactivo(p, Env_o_actual.codigoProblema) != -1) continue; //Problema inactivo.
        envNiv[Niveles[Env_o_actual.codigoProblema]]++;
        if(Usados.find(make_pair(Env_o_actual.codigoProblema, Env_o_actual.codigoProblema)) != Usados.end()) continue;
        if(Env_o_actual.veredicto != 1) continue;
        acNiv[Niveles[Env_o_actual.codigoProblema]]++;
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
    Salida<<"Puesto. "<<setw(40)<<"Nombre."<<" "<<setw(8)<<"Puntaje."<<" "<<setw(7)<<"Env_os."<<"\n";
    forn(i, eOrd.size()) if(eOrd[i].Activo) Salida<<setw(7)<<i + 1<<" "<<setw(40)<<eOrd[i].nombre<<" "<<setw(8)<<pts[i]<<" "<<setw(7)<<totEnv[i]<<"\n";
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
    if(anio >= 10000) return false;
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
bool compararSalidas(const char* fGen, const char* fEsp, int& valorFallo){
    ifstream Esperado(fEsp);
    ifstream Generado(fGen);
    vector<string> Valores_esperados, Valores_generados;
    string Cadenita;
    while(Esperado>>Cadenita) Valores_esperados.pb(Cadenita);
    while(Generado>>Cadenita) Valores_generados.pb(Cadenita);
    Esperado.close();
    Generado.close();
    if(int(Valores_esperados.size()) != int(Valores_generados.size())){
        valorFallo = min(int(Valores_generados.size()), int(Valores_esperados.size()));
        return false;
    }
    for(valorFallo = 0; valorFallo < int(Valores_esperados.size()); valorFallo++){
        if(Valores_esperados[valorFallo] != Valores_generados[valorFallo]){
            //cerr<<"Falló. "<<Valores_esperados[valorFallo]<<" "<<Valores_generados[valorFallo]<<"\n";
            return false;
        }
    }
    return true;
}
//======== MOSTRAR ========
void mostrarProblemas(const vector<Problema>& p){
    cout<<"C_digo. "<<setw(35)<<"T_tulo."<<" "<<setw(11)<<"Dificultad."<<" "<<setw(8)<<"Puntaje."<<"\n";
    for(auto Mostrable: p) if(Mostrable.Activo) cout<<setw(7)<<Mostrable.codigo<<" "<<setw(35)<<Mostrable.titulo<<" "<<setw(11)<<((Mostrable.nivel == 1) ? "B_sico" : ((Mostrable.nivel == 2) ? "Intermedio" : "Avanzado"))<<" "<<setw(8)<<Mostrable.puntos<<"\n";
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
    for(auto Mostrable: e) if(Mostrable.Activo) cout<<setw(7)<<Mostrable.codUniv<<" "<<Mostrable.nombre<<"\n";
}
void mostrarHistorialEst(const vector<Estudiante>& e, const vector<Problema>& p, const vector<Envio>& v, int codUniv){
    int _ndice = buscarEstudiante(e, codUniv);
    if(_ndice == -1){
        cout<<"Estudiante no encontrado.\n";
        return;
    }
    cout<<"Historial de env_os del estudiante "<<e[_ndice].nombre<<".\n";
    cout<<"C_digo de env_o. "<<setw(12)<<"Fecha."<<" "<<setw(19)<<"C_digo de problema."<<" "<<setw(20)<<"Veredicto."<<"\n";
    for(auto Verificable: v){
        if(Verificable.codUniv == codUniv and Verificable.Activo){
            string Fecha_actual = string('0', 2 - int(to_string(Verificable.dia).size())) + to_string(Verificable.dia) + "/" + string('0', 2 - int(to_string(Verificable.mes).size())) + to_string(Verificable.mes) + "/" + string('0', 4 - int(to_string(Verificable.anio).size())) + to_string(Verificable.anio);
            Fecha_actual.erase(remove_if(all(Fecha_actual), [](const char& a){
                return (int(a) < int('0') or int(a) > int('9')) and a != '/';
            }), Fecha_actual.end());
            while(int(Fecha_actual.size()) < 12){
                Fecha_actual = " " + Fecha_actual;
                //cerr<<int(Fecha_actual.size())<<Fecha_actual<<".\n";
            }
            cout<<setw(16)<<Verificable.idEnvio<<" "<<Fecha_actual<<" "<<setw(19)<<Verificable.codigoProblema<<" "<<setw(20)<<((Verificable.veredicto == 1) ? "Aceptado" : ((Verificable.veredicto == 2) ? "Respuesta incorrecta" : "Error de compilaci_n"))<<"\n";
        }
    }
}
void mostrarRanking(const vector<Estudiante>& eOrd, const vector<int>& pts, const vector<int>& totEnv){
    cout<<"Tabla de posiciones.\n";
    cout<<"Puesto. "<<setw(40)<<"Nombre."<<" "<<setw(8)<<"Puntaje."<<" "<<setw(7)<<"Env_os."<<"\n";
    forn(i, eOrd.size()) if(eOrd[i].Activo) cout<<setw(7)<<i + 1<<" "<<setw(40)<<eOrd[i].nombre<<" "<<setw(8)<<pts[i]<<" "<<setw(7)<<totEnv[i]<<"\n";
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
void mostrarEstudiantesInactivos(const vector<Estudiante>& e){
    cout<<"C_digo. Nombre.\n";
    for(auto Mostrable: e) if(!Mostrable.Activo) cout<<setw(7)<<Mostrable.codUniv<<" "<<Mostrable.nombre<<"\n";
}
void mostrarProblemasInactivos(const vector<Problema>& p){
    cout << "C_digo. " << setw(35) << "T_tulo." << " " << setw(11) << "Dificultad." << " " << setw(8) << "Puntaje." << endl;
    for(auto Mostrable: p){
        if(!Mostrable.Activo){
            cout << setw(7) << Mostrable.codigo << " " << setw(35) << Mostrable.titulo << " " << setw(11) << ((Mostrable.nivel == 1) ? "B_sico" : ((Mostrable.nivel == 2) ? "Intermedio" : "Avanzado")) << " " << setw(8) << Mostrable.puntos << endl;
        }
    }
}
//======== CONTROL ========
void ejecutarMenu(vector<Problema>& p, vector<Estudiante>& e, vector<Envio>& v){
    int opc;

    do{
        guardarBinarios(p, e, v);
        system("clear");
        cout << "===== SISTEMA JUEZ =====" << endl;
        cout << "1. Registrar ejercicio." << endl;
        cout << "2. Listar ejercicios." << endl;
        cout << "3. Buscar ejercicio." << endl;
        cout << "4. Modificar ejercicio." << endl;
        cout << "5. Desactivar ejercicio." << endl;
        cout << "6. Registrar participante." << endl;
        cout << "7. Listar participantes." << endl;
        cout<<"8. Modificar el nombre de un participante.\n";
        cout << "9. Desactivar un participante." << endl;
        cout << "10. Evaluar codigo fuente." << endl;
        cout << "11. Consultar historial." << endl;
        cout << "12. Ranking de participantes." << endl;
        cout << "13. Efectividad por nivel." << endl;
        cout << "14. Exportar boletin." << endl;
        cout << "15. Reactivar un problema." << endl;
        cout << "16. Mostrar problemas desactivados." << endl;
        cout << "17. Reactivar un estudiante." << endl;
        cout << "18. Mostrar estudiantes desactivados." << endl;
        cout << "0. Salir y guardar" << endl;
        opc = leerEntero("Seleccione una opcion: ", 0, 18);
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
                int cod = leerEntero("Ingrese codigo: ", 0, INT_MAX);
                int idx = buscarProblema(p, cod);
                if(idx == -1)
                    cout << "Problema no encontrado." << endl;
                else
                    mostrarDetalleProblema(p[idx]);
                break;
            }
            case 4:
            {
                mostrarProblemas(p);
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
                int idx = confirmarBajaProblema(p);
                if(idx != -1)
                {
                    desactivarProblema(p, idx);
                    cout << "Problema desactivado." << endl;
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
                int Posici_n = buscarEstudiante(e, leerEntero("D_ el c_digo del estudiante a modificar.\n", 0, INT_MAX));
                if(Posici_n == -1) cout<<"Estudiante no encontrado.\n";
                else Modificar_nombre(e, Posici_n);
            }
            break;
            case 9:
            {
                int idx = confirmarBajaEstudiante(e);
                if(idx != -1)
                {
                    desactivarEstudiante(e, v, idx);
                    cout << "Participante desactivado." << endl;
                }
                break;
            }
            case 10:
                evaluarEnvio(p, e, v);
                break;
            case 11:
            {
                int cod = leerEntero("Ingrese codigo universitario: ", 0, INT_MAX);
                int idx = buscarEstudiante(e, cod);
                if(idx == -1)
                    cout << "Estudiante no encontrado." << endl;
                else
                    mostrarHistorialEst(e, p, v, cod);
                break;
            }
            case 12:
            {
                vector<Estudiante> eOrd;
                vector<int> pts, totEnv;
                construirRanking(e, p, v, eOrd, pts, totEnv);
                mostrarRanking(eOrd, pts, totEnv);
                break;
            }
            case 13:
                int envNiv[3], acNiv[3];
                calcularEstadisticasNivel(p, v, envNiv, acNiv);
                mostrarEstadisticasNivel(envNiv, acNiv);
                break;

            case 14:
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
            case 15:
            {
                mostrarProblemasInactivos(p);
                int idx = confirmarReactivacionProblema(p);
                if(idx != -1)
                {
                    reactivarProblema(p, idx);
                    cout << "Problema reactivado." << endl;
                }
                break;
            }
            case 16:
                mostrarProblemasInactivos(p);
                break;
            case 17:
                Reactivar_estudiante(e, v, leerEntero("D_ el c_digo del estudiante a reactivar.\n", 0, INT_MAX));
            break;
            case 18:
                mostrarEstudiantesInactivos(e);
            break;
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
    int valorFallo;
    cout << "Ingrese codigo universitario: ";
    cin >> nuevo.codUniv;
    posE = buscarEstudiante(e, nuevo.codUniv);
    if(posE == -1){
        cout << "Estudiante no encontrado." << endl;
        return;
    }
    cout<<"Estudiante: "<<e[posE].nombre<<".\n";
    cout << "Ingrese codigo del problema: ";
    cin >> nuevo.codigoProblema;
    posP = buscarProblema(p, nuevo.codigoProblema);
    if(posP == -1){
        cout << "Problema no encontrado." << endl;
        return;
    }
    cout<<"Problema: "<<p[posP].titulo<<".\n";
    cout << "Ingrese archivo cpp: ";
    cin >> ws;
    cin.getline(nuevo.archivoCpp, Longitud_de_archivo);
    if(!existeArchivo(nuevo.archivoCpp)){
        cout << "El archivo no existe." << endl;
        return;
    }
    nuevo.idEnvio = generarId<Envio>(v);
    leerFecha(nuevo.dia, nuevo.mes, nuevo.anio);
    if(!compilarCodigo(nuevo.archivoCpp)){
        nuevo.veredicto = 3;
    }else{
        cout<<"Se está evaluando el código. Si el juez tarda mucho, es posible que haya enviado el código incorrecto o su código sea muy lento.\n";
        ejecutarPrograma(p[posP].archivoIn, "salida_temp.txt");

        if(compararSalidas("salida_temp.txt", p[posP].archivoOut, valorFallo)){
            nuevo.veredicto = 1;
        }else{
            nuevo.veredicto = 2;
            cout << "Respuesta incorrecta. Valor: " << valorFallo << endl;
        }
        system("echo _ > salida_temp.txt");
    }
    registrarEnvio(v, nuevo);
    cout << "ID del envio: " << nuevo.idEnvio << endl;
    string Veredicto;
    if(nuevo.veredicto == 1) Veredicto = "Aceptado.";
    else if(nuevo.veredicto == 2) Veredicto = "Respuesta incorrecta.";
    else Veredicto = "Error de compilaci_n.";
    cout << "Veredicto: " << Veredicto << endl;
}
