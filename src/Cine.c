#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include "cine.h"

void crearSala (Asiento **sala, int filas, int columnas ) {
	int prem=0;
	char letra=' ';
	int columna=0;
	
	//Se establecen los valores iniciales
	for(int y = 0; y<columnas; y++) {
		for(int x=0; x<filas; x++) {
			sala[y][x].estado='O';
			sala[y][x].tipo='N';
		}
	}
	imprimir_sala(sala, filas, columnas, 1);
	
	//Se configuran los asientos preferenciales
	do {
		printf("Si desea ingresar asientos preferenciales, ingrese el numero de filas para asientos preferenciales. Si no, ingrese 0: ");
		scanf("%d", &prem);
	} while (prem>filas);
	if (prem>0) {
		for (int i=0; i<prem; i++) {
			do {
				printf("\nIngrese la fila a modificar ");
				scanf(" %c", &letra);
				columna = convertir_letra(letra);
			} while (columna<0 || columna>columnas);
			for (int x=0; x<filas; x++) {
				sala[columna][x].tipo = 'P';
			}
			imprimir_sala(sala, filas, columnas, 1);
		}
	}
	printf("\nSala creada.\n");
}

void crearPelicula(Pelicula peliculas[], int i) {
	//Lee los datos de la pelicula
	char *c;
	printf("\nIngrese el nombre de la pelicula: ");
	getchar();
	fgets(peliculas[i].titulo, MAX_NOMBRE, stdin);
	c = strchr(peliculas[i].titulo, '\n');
	if (c) *c = 0;
	printf("Ingrese el genero de la pelicula: ");
	fgets(peliculas[i].genero, MAX_GENERO, stdin);
	c = strchr(peliculas[i].genero, '\n');
	if (c) *c = 0;
	printf("Ingrese la clasificacion de la pelicula: ");
	fgets(peliculas[i].clasificacion, MAX_CLASIFICACION, stdin);
	c = strchr(peliculas[i].clasificacion, '\n');
	if (c) *c = 0;
	printf("Ingrese la duracion de la pelicula (en minutos): ");
	scanf(" %d", &peliculas[i].duracion);
	printf("Pelicula creada. \n\n");
}

void crearFuncion(Funcion funciones[], int i, Pelicula peliculas[], int b, int nf) {
	char *c;
	int comp=0;
	//Ingreso del numero de pelicula
	printf("\nIngrese el numero de la pelicula\n");
	imprimir_peliculas(peliculas, b);
	scanf(" %d", &funciones[i].num_pelicula);
	funciones[i].num_pelicula=funciones[i].num_pelicula-1;
	//Ingreso de la hora
	do {
		getchar();
		printf("Ingrese el horario de la pelicula (hora militar): ");
		fgets(funciones[i].horario, MAX_HORARIO, stdin);
		c = strchr(funciones[i].horario, '\n');
		if (c) *c = 0;
		//Comprobacion del horario
		comp=comprobar_horario(funciones, i);
	} while (comp==1);
	printf("\nIngrese el valor de la boleta normal: ");
	scanf(" %f", &funciones[i].precio_normal);
	printf("\nIngrese el valor de la boleta preferencial: ");
	scanf(" %f", &funciones[i].precio_preferencial);
	printf("Funcion creada.\n\n");
}

void imprimir_peliculas(Pelicula peliculas[], int b) {
	//Funcion chiquitita
	for(int i=0; i<b; i++) {
		printf("%d. %s\n", i+1, peliculas[i].titulo);
	}
}

void imprimir_cartelera(Pelicula peliculas[], Funcion funciones[], int pel, int func) {
	//Solo es un ciclo for que recorre las listas
	for(int i=0; i<pel; i++) {
		printf("\n\nTitulo: %s\nGenero: %s\nDuracion: %d minutos\nClasificacion: %s\nFunciones: ", peliculas[i].titulo, peliculas[i].genero, peliculas[i].duracion, peliculas[i].clasificacion);
		for(int x=0; x<func; x++) {
			if(funciones[x].num_pelicula == i) {
				printf("%s, ", funciones[x].horario);
			}
		}
		printf("\n\n");
	}
}

void imprimir_funciones(Pelicula peliculas[], Funcion funciones[], int pel, int func) {
	//Solo es un ciclo for que recorre las listas
	for(int i=pel; i<func; i++) {
		printf("%d. %s\nHora: %s\n\n", i+1, peliculas[funciones[i].num_pelicula].titulo, funciones[i].horario);
	}
	printf("Opcion: ");
}
void imprimir_sala(Asiento **salap, int filas, int columnas, int op) {
	printf("\n");
	//Calculo para la posicion de "PANTALLA"
	int pantalla= (filas*4-6)/2;
	if (pantalla<0) {
		pantalla=0;
	}
	for (int n=0; n<pantalla; n++) {
		printf(" ");
	}
	printf("PANTALLA\n\n ");
	
	for (int n=0; n<filas; n++) {
		if (n<9) {
			printf("  %d ", n+1);
		} else {
			printf(" %d ", n+1);
		}
	}
	//Dependiendo del valor de op, cambia el modo de impresion
	if (op==0) {
		for(int y = 0; y<columnas; y++) {
			printf("\n%c ", 65+y);
			for(int x=0; x<filas; x++) {
				printf("|%c| ", salap[y][x].estado);
			}
			printf("\n");
		}
	} else {
		for(int y = 0; y<columnas; y++) {
			printf("\n%c ", 65+y);
			for(int x=0; x<filas; x++) {
				
				printf("|%c| ", salap[y][x].tipo);
			}
			printf("\n");
		}
	}
	printf("\n");
}

void vender_asiento(Funcion funciones[], Pelicula peliculas[], int fs, int cs, int nf, int op2 ) {
	int fila, columna, comp=0;
	float precio;
	char fil, enter;
	printf("\nSala 1 - %s\nHora: %s\n", peliculas[funciones[op2].num_pelicula].titulo, funciones[op2].horario);
	imprimir_sala(funciones[op2-1].sala, fs, cs, 0);
	//Ingreso del asiento
	do {
		printf("Escriba la fila del asiento: ");
		scanf(" %c",&fil);
		fila=convertir_letra(fil);
		printf("\nEscriba la columna del asiento: ");
		scanf(" %d",&columna);
		columna-=1;
		if(funciones[op2].sala[fila][columna].estado=='X') {
			comp=1;
			printf("Asiento ocupado. Escoja otro");
		}
	} while(comp==1);
	//Precio por asiento	
	funciones[op2].sala[fila][columna].estado='X';
	if(funciones[op2].sala[fila][columna].tipo =='P') {
		precio = funciones[op2].precio_preferencial;
	} else {
		precio = funciones[op2].precio_normal;
	}
	//Imprime todo
	imprimir_sala(funciones[op2].sala, fs, cs, 0);
	printf("Resumen de la compra:\n\nFuncion: %s\nHora: %s\nAsiento: %d%c\nSala: 1\n\nPrecio: $%f\n\nPresione ''V'' y despues ''Enter'' para validar la compra...", peliculas[funciones[op2].num_pelicula].titulo, funciones[op2].horario, columna+1, fil, precio);
	scanf(" %c", &enter);
	printf("\n\nVenta completada. Que disfrute su pelicula.\n\n" );
}
int convertir_letra(char letra) {
	//Literalmente solo convierte letras en un valor numerico
	if (letra>=97) {
		return letra-97;
	} else {
		return letra-65;
	}
}

void main_str(int a) {
	//Esta funcion solo sirve para imprimir ciertos mensajes de los menus
	switch(a) {
	case 1:
		printf("Bienvenido a tu gestor de salas de cine\n\nVamos a empezar creando tu sala...\n\nIngrese el numero de filas de su sala: ");
		break;
	case 2:
		printf("\nMenu\n\nSeleccione una opcion:\n\n1) Mostrar cartelera\n\n2) Mostrar sala de cine\n\n3) Vender asientos\n\n4) Listar clientes\n\n5) Salir.\n\nOpcion: ");
		break;
	case 3:
		printf("\nEscoja una funcion\n");
		break;
	}
}


int comprobar_horario(Funcion funciones[], int pos) {
	int rev=1;
	for (int i=0; i<pos; i++) {
		for (int let=0; let<strlen(funciones[pos].horario); let++){
			if(funciones[pos].horario[let]!=funciones[i].horario[let]) {
				rev=0;
			}
		}
		if (rev==1){
			printf("Ya hay otra funcion programada para esa hora. Inténtelo de nuevo.\n");
			return 1;
		}
	}
	return 0;
}
ListaClientes* crearListaClientes() {
	
	// 1. Pedir memoria para la estructura
	ListaClientes *lista = (ListaClientes*) malloc(sizeof(ListaClientes));
	
	// Validar si malloc fallo
	if (lista == NULL) {
		printf("Error: No se pudo asignar memoria para la lista.\n");
		return NULL; 
	}
	
	// 2. Pedir memoria para el arreglo interno
	lista->cliente = (Cliente*) malloc(sizeof(Cliente) * CAPACIDAD_INICIAL);
	
	// Validar si malloc fallo
	if (lista->cliente == NULL) {
		printf("Error: No se pudo asignar memoria para el arreglo de clientes.\n");
		// Liberar la memoria del paso 1 si el paso 2 falla
		free(lista); 
		return NULL;
	}
	
	// 3. Inicializar valores
	lista->cantidad = 0;
	lista->capacidad = CAPACIDAD_INICIAL;
	
	return lista; 
}


void agregarCliente(ListaClientes *lista, Cliente cliente) {
	
	if (lista == NULL) {
		printf("Error: La lista es NULL.\n");
		return; 
	}
	
	// 1. Revisar si la lista esta llena
	if (lista->cantidad == lista->capacidad) {
		
		// Aumentar la capacidad (ej. en 5 mas)
		int nuevaCapacidad = lista->capacidad + 5; 
		
		// Pedir mas memoria con realloc
		Cliente *nuevoArreglo = (Cliente*) realloc(lista->cliente, nuevaCapacidad * sizeof(Cliente));
		
		// Validar si realloc fallo
		if (nuevoArreglo == NULL) {
			printf("Error: No se pudo redimensionar el arreglo (realloc fallo).\n");
			return; 
		}
		
		// Actualizar puntero y capacidad
		lista->cliente = nuevoArreglo;
		lista->capacidad = nuevaCapacidad;
	}
	
	// 2. Copiar los datos en la posicion libre
	strcpy(lista->cliente[lista->cantidad].nombre, cliente.nombre);
	strcpy(lista->cliente[lista->cantidad].telefono, cliente.telefono);
	
	// 3. Incrementar la cantidad
	lista->cantidad++;
}

void listarClientes(ListaClientes *lista) {
	if (lista == NULL) {
		printf("Error: La lista es NULL.\n");
		return;
	}
	
	printf("\n--- LISTADO DE CLIENTES ---\n\n");
	if (lista->cantidad == 0) {
		printf("No hay clientes registrados.\n");
	} else {
		// Recorrer el arreglo y mostrar cada cliente
		for (int i = 0; i < lista->cantidad; i++) {
			printf("  Cliente %d: %s, Tel: %s\n", 
				   i + 1, 
				   lista->cliente[i].nombre, 
				   lista->cliente[i].telefono);
		}
	}
	printf("----------------------------\n");
}





