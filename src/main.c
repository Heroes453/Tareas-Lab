#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include "cine.h"

int main() {
	int x=1, y=1, np, nf, op=0, op2=0, nc;
	char *c;
	ListaClientes *lista = crearListaClientes();
	Cliente c1;
	if (lista == NULL) {
		printf("ERROR: 'crearListaClientes' fallo.\n");
		return 1; 
	}
	//Creacion de la sala de cine
	main_str(1);
	scanf(" %d", &y);
	printf("Ahora ingrese el numero de columnas: ");
	scanf(" %d", &x);
	Asiento **salai = malloc(y * sizeof(Asiento *));
	for (int i = 0; i <y; i++) {
		salai[i] = malloc(x * sizeof(Asiento));
	}
	crearSala(salai, x,y);
	
	//Creacion de Peliculas
	printf("Cuantas Peliculas va a crear? ");
	scanf("%d", &np);
	Pelicula peliculas[np];
	for (int i=0; i<np; i++) {
		printf("\nPelicula NO. %d", i+1);
		crearPelicula(peliculas, i);
	}
	
	//Creacion de funciones
	printf("Cuantas Funciones va a crear? ");
	scanf("%d", &nf);
	Funcion funciones[nf];
	for (int i=0; i<nf; i++) {
		printf("\nFuncion NO. %d", i+1);
		crearFuncion(funciones, i, peliculas, np, nf);
		funciones[i].sala=salai;
	}
	
	//Creacion de clientes
	printf("Cuantas clientes va a crear? ");
	scanf("%d", &nc);
	for (int i=0; i<nc; i++) {
		getchar();
		printf("\nCliente NO. %d\n", i+1);
		printf("Ingrese el nombre del cliente: ");
		fgets(c1.nombre, MAX_NOMBRE, stdin);
		c = strchr(c1.nombre, '\n');
		if (c) *c = 0;
		printf("Ingrese el numero del cliente: ");
		fgets(c1.telefono, MAX_TELEFONO, stdin);
		c = strchr(c1.telefono, '\n');
		agregarCliente(lista, c1);
	}
	
	//Menu y opciones
	do {
		main_str(2);
		scanf(" %d", &op);
		switch(op) {
		case 1:
			imprimir_cartelera(peliculas, funciones, np, nf);
			break;
		case 2:
			main_str(3);
			imprimir_funciones(peliculas, funciones, 0, nf);
			scanf("%d", &op2);
			imprimir_funciones(peliculas, funciones, op2, op2+1);
			imprimir_sala(funciones[op2-1].sala, x, y, 0);
			break;
		case 3:
			main_str(3);
			imprimir_funciones(peliculas, funciones, 0, nf);
			scanf(" %d", &op2);
			vender_asiento(funciones, peliculas, x, y, nf, op2-1);
			break;
		case 4:
			listarClientes(lista);
			break;
		default:
			printf("\nError. Intente de nuevo\n\n");
			main_str(2);
		}
	} while (op !=5);
	
	printf("\nGracias por usarme. Que tenga un buen dia\n");
	free(lista);
	free(salai);
	free(peliculas);
	free(funciones);
	return 0;
}



