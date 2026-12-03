#define _CRT_SECURE_NO_WARNINGS
#include <conio.h>
#include <locale.h>
#include <sslib/SSLib.h>

// Tema 8, Demo fundamental de memoria compartida.
// Ejecutar dos instancias a la vez (Ctrl+F5 dos veces, 
// con varios segundos de separación: las dos imprimen distintas 
// direcciones para contador, pero ambas tienen el mismo valor del contador.
// La dirección no coincide porque, aunque el dato está en la misma direccion física, 
// cada proceso tiene su propia tabla de páginas virtuales, y la dirección virtual 
// probablemente sea distinta en cada proceso.
int main(int argc, char *argv[]) {
	setlocale(LC_ALL, "Spanish"); // Previo

	int* pcontador=NULL;
	const char* nombreMapa = "ContadorCompartido";
	// <-- Este bloque sustituye a new/malloc
	// Crea el mapa o, si ya existe, lo abre: el kernel lo hace en una sola operación
	HANDLE hMapa = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE,
		0, sizeof(int), nombreMapa); // el nombre del mapa es el que permite compartirlo entre procesos
	// Si ya existe, devuelve el handle y  activa el flag ERROR_ALREADY_EXISTS, 
	// que podemos consultar con GetLastError() (aunque realmente no es un error, sino un aviso de que ya existía)
	bool esPrimeraInstancia = (GetLastError() != ERROR_ALREADY_EXISTS); // true si es el primer proceso que crea el mapa, false si ya existía
	CheckError(hMapa == NULL, 1, "ERROR creando o abriendo el mapa de memoria compartida");
	// Se pide al kernel que nos devuelva un puntero a la zona de memoria compartida
	pcontador = (int*)MapViewOfFile(hMapa, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(*pcontador));
	CheckError(pcontador == NULL, 2, "ERROR mapeando el mapa de memoria compartida");
	// --> Fin del bloque que sustituye a new/malloc. Al contrario que en new/malloc, la memoria ya está a 0.
	
	printf("\nPulse la tecla ESC para terminar\n\n");
	while (true) {
		printf("Dir: 0x%p, contenido: %d \r", pcontador, *pcontador);
		Sleep(1000);
		if (_kbhit()){
			if (_getch() == 27)  // Tecla ESC
				break;
		}
		if (esPrimeraInstancia) {
			(*pcontador)++;
		}
	}
	// Esto es el equivalente al delete/free, aunque en realidad no es necesario,
	// ya que el kernel lo hace al terminar el proceso, pero es buena práctica
	UnmapViewOfFile(pcontador); 
	CloseHandle(hMapa);
	return 0;
}