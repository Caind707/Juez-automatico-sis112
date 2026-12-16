# Juez Automático Local en C++ (SIS-112)
**Universidad Católica Boliviana "San Pablo"**  
**Carrera:** Ingeniería de Sistemas  
**Materia:** Programación I (SIS-112)  
**Estudiantes:** Camila Indira Flores Condori  
                 Gabriel Alberto Cruz Nogales  
**Docente:** M.Sc. Orlando Rivera J.  

---

## Descripción del Proyecto
El **Juez Automático Local** es una aplicación de consola desarrollada en **C++ estándar** orientada a la evaluación automática de soluciones de programación competitiva y académica por niveles de dificultad.  
El sistema compila archivos de código fuente en C++ (`.cpp`) mediante el compilador `g++`, inyecta conjuntos de datos de prueba desde archivos planos (`in_*.txt`) utilizando redirección de entradas/salidas estándar (`<` y `>`) y compara token por token la salida generada frente a la solución esperada (`out_*.txt`), emitiendo veredictos en tiempo real.

---

## Funcionalidades Principales (Menú 0 – 18)
* **Gestión de Ejercicios (Opciones 1–5, 15–16):**
  * Registro con asignación automática de código correlativo, nivel (`1 = Básico`, `2 = Intermedio`, `3 = Avanzado`), puntaje y validación de existencia de archivos de entrada/salida.
  * Listado tabular de ejercicios activos y búsqueda detallada por código.
  * Modificación selectiva (nivel, puntaje, rutas de entrada/salida) o completa manteniendo intactos los campos no seleccionados.
  * Borrado lógico (`Activo = false`), listado de ejercicios desactivados y reactivación con confirmación.
* **Gestión de Participantes (Opciones 6–9, 17–18):**
  * Registro de estudiantes con código universitario correlativo.
  * Edición de nombre conservando código, envíos históricos y puntaje acumulado.
  * Desactivación lógica en cascada (oculta al participante y sus envíos) y reactivación completa.
* **Evaluación Automática e Historial (Opciones 10–11):**
  * Compilación automática del archivo `.cpp` enviado mediante `g++`, redirección de entrada/salida estándar y comparación token por token contra la salida esperada.
  * Asignación de veredictos:
    * `1` (**Aceptado**): La salida generada coincide exactamente con la salida esperada y suma el puntaje del problema una única vez por estudiante.
    * `2` (**Respuesta incorrecta**): Se detecta una discrepancia en el resultado, indicando el índice del primer valor discrepante.
    * `3` (**Error de compilación**): El código entregado presenta errores de sintaxis o bibliotecas al compilar con `g++`.
  * Consulta cronológica del historial de envíos activos por estudiante con validación de fechas reales.
* **Reportes y Exportación (Opciones 12–14):**
  * **Ranking de participantes:** Ordenado por mayor puntaje acumulado (sin duplicar puntos por problema resuelto), menor cantidad de envíos y orden alfabético.
  * **Efectividad por nivel:** Conteo de envíos totales y aceptados desglosados por dificultad (`Básico`, `Intermedio`, `Avanzado`).
  * **Exportación de boletín:** Generación y actualización automática de `tabla_posiciones.txt`.

---

## Estructura del Repositorio
```text
Juez-automatico-sis112/
├── README.md                     <-- Documentación principal del proyecto
├── .gitignore                    <-- Reglas para omitir archivos temporales
└── SRC/
    ├── Main.cpp                  <-- Código fuente modular completo del sistema
    ├── main.exe                  <-- Ejecutable compilado
    ├── problemas.dat             <-- Base binaria precargada con ejercicios
    ├── estudiantes.dat           <-- Base binaria precargada con participantes
    ├── envios.dat                <-- Base binaria precargada con envíos históricos
    ├── tabla_posiciones.txt      <-- Boletín precargado con ranking y estadísticas
    └── Casos/
        ├── Multiplicaci_n_de_matrices.pdf
        ├── Pol_gono.pdf
        ├── Primalidad.pdf
        ├── Matriz.cpp            <-- Solución de prueba: Multiplicación de Matrices
        ├── Primos.cpp            <-- Solución de prueba: Verificación de Primalidad
        ├── Sombra.cpp            <-- Solución de prueba: Sombra Poligonal 3D
        ├── in_101.txt            <-- Caso de entrada: Multiplicación de Matrices
        ├── out_101.txt           <-- Salida esperada: Multiplicación de Matrices
        ├── in_102.txt            <-- Caso de entrada: Verificación de Primalidad
        ├── out_102.txt           <-- Salida esperada: Verificación de Primalidad
        ├── in_103.txt            <-- Caso de entrada: Sombra Poligonal 3D
        └── out_103.txt           <-- Salida esperada: Sombra Poligonal 3D
```

---

## Menú de Opciones del Sistema (18 Funciones)
1. **Registrar ejercicio:** Agrega un problema con código correlativo, nivel, puntaje y validación de rutas de prueba.
2. **Listar ejercicios:** Muestra los problemas activos por nivel de dificultad y puntaje.
3. **Buscar ejercicio:** Consulta rápida de la ficha completa de un problema activo por código.
4. **Modificar ejercicio:** Actualiza de forma selectiva o total el nivel, puntaje o rutas de prueba.
5. **Desactivar ejercicio:** Realiza el borrado lógico de un problema activo sin perder su registro.
6. **Registrar participante:** Alta de estudiante con código universitario correlativo.
7. **Listar participantes:** Muestra la lista de alumnos activos registrados.
8. **Modificar el nombre de un participante:** Corrige el nombre conservando su código e historial.
9. **Desactivar un participante:** Desactiva lógicamente al alumno y todos sus envíos asociados.
10. **Evaluar código fuente:** Compila el `.cpp` con `g++`, ejecuta y emite el veredicto (`1`, `2` o `3`).
11. **Consultar historial:** Revisa cronológicamente los envíos activos y resultados de un participante.
12. **Ranking de participantes:** Ordena participantes por puntaje acumulado, eficiencia de envíos y nombre.
13. **Efectividad por nivel:** Calcula envíos totales y aciertos en Básico, Intermedio y Avanzado.
14. **Exportar boletín:** Genera o actualiza `tabla_posiciones.txt` con el ranking y estadísticas vigentes.
15. **Reactivar un problema:** Restaura un ejercicio previamente desactivado.
16. **Mostrar problemas desactivados:** Lista los ejercicios que se encuentran inactivos.
17. **Reactivar un estudiante:** Restaura un participante desactivado junto con su historial de envíos.
18. **Mostrar estudiantes desactivados:** Lista los participantes que se encuentran inactivos.
0. **Salir y guardar:** Guarda toda la información en los archivos binarios `.dat` y cierra el sistema.

---

## Arquitectura Modular
El código en `Main.cpp` está estructurado en siete bloques funcionales independientes:
1. **`INGRESAR`:** Lectura validada de enteros, fechas, registros, modificaciones y confirmaciones.
2. **`ACTUALIZAR`:** Inserción, edición y cambio de estado lógico (`Activo`) en vectores en memoria.
3. **`CALCULAR`:** Búsquedas de activos/inactivos, generación de IDs, cálculo de puntajes, estadísticas y ordenamiento del ranking.
4. **`ARCHIVO`:** Lectura y escritura de archivos binarios (`.dat`), exportación de `tabla_posiciones.txt`, compilación y ejecución externa.
5. **`DECIDIR`:** Validación de existencia de archivos, fechas de calendario y comparación de salidas.
6. **`MOSTRAR`:** Formateo tabular de listados activos/inactivos, detalles, historiales y reportes en consola.
7. **`CONTROL`:** Orquestación del menú principal (`0` a `18`) y flujo completo de evaluación de envíos.

---

## Requisitos, Compilación y Ejecución

### Requisitos
* Sistema operativo de 64 bits (Windows, Linux o WSL).
* Compilador **GCC / `g++`** instalado y configurado en la variable de entorno `PATH` (necesario tanto para compilar el sistema como para que el juez compile las soluciones `.cpp` durante la evaluación).

### Compilación y Ejecución desde Terminal
```bash
# 1. Ubíquese dentro de la carpeta SRC del proyecto:
cd ruta_del_proyecto/SRC

# 2. Compile el código fuente:
g++ Main.cpp -o main.exe

# 3. Ejecute el sistema desde la misma carpeta SRC:
# En Windows (PowerShell / CMD):
.\main.exe

# En Linux / WSL / Git Bash:
./main.exe
```

> **Nota:** Ejecute siempre el programa dentro de la carpeta `SRC` para que cargue correctamente los archivos `.dat` precargados y resuelva las rutas relativas hacia `Casos/`.
