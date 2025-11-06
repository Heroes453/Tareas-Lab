#ifndef CINE_H
#define CINE_H

// --- Macros para tamaños de strings ---
#define CAPACIDAD_INICIAL 5
#define MAX_TITULO 100
#define MAX_GENERO 50
#define MAX_CLASIFICACION 10
#define MAX_HORARIO 20
#define MAX_NOMBRE 100
#define MAX_TELEFONO 15
#define CAPACIDAD_INICIAL 5

typedef struct {
	char titulo[MAX_TITULO];
	char genero[MAX_GENERO];
	int duracion;
	char clasificacion[MAX_CLASIFICACION];
} Pelicula;


typedef struct {
	int fila;
	int columna;
	int estado; // 0: libre, X: ocupado
	char tipo; // 'N': normal, 'P': preferencial
} Asiento;
typedef Asiento**Sala;


typedef struct {
	int num_pelicula;
	char horario[MAX_HORARIO];
	Asiento **sala; 
	int filas;
	int columnas;
	float precio_normal;
	float precio_preferencial;
} Funcion;


typedef struct {
	char nombre[MAX_NOMBRE];
	char telefono[MAX_TELEFONO];
} Cliente;


typedef struct {
	Cliente *cliente; // Puntero al arreglo dinamico
	int cantidad;      // Cuantos clientes hay
	int capacidad;     // Cuantos clientes puede guardar (antes de realloc)
} ListaClientes;

// --- Prototipos de Funciones ---

/* * Funciones de Gestion de Clientes (Implementacion del estudiante)
*/
ListaClientes* crearListaClientes();
void liberarListaClientes(ListaClientes *lista);
void agregarCliente(ListaClientes *lista, Cliente cliente);
void listarClientes(ListaClientes *lista);

/* * Funciones de Gestion de Sala (Matriz)
*/
void crearSala(Asiento **sala, int filas , int columnas );
void liberarSala(Asiento **sala, int filas);

/* * Funciones de Inicializacion y Visualizacion
*/

void crearPelicula(Pelicula peliculas[], int i);
void crearFuncion(Funcion funciones[], int i, Pelicula peliculas[], int b, int nf);
void imprimir_peliculas(Pelicula peliculas[], int b);
void imprimir_cartelera(Pelicula peliculas[], Funcion funciones[], int pel, int func);
void imprimir_funciones(Pelicula peliculas[], Funcion funciones[], int pel, int func );
void imprimir_sala(Asiento **salap, int filas, int columnas, int op);
void main_str(int a);

/* * Funciones de Operacion (Ventas, Reservas)
*/
void vender_asiento(Funcion funciones[], Pelicula peliculas[], int fs, int cs, int nf, int op2 );
int comprobar_horario(Funcion funciones[], int pos);

/* * Funcion Adicional
*/
int convertir_letra(char letra);


#endif // CINE_H

