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