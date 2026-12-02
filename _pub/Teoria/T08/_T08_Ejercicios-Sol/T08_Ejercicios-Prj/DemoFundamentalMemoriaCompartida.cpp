#define _CRT_SECURE_NO_WARNINGS
#include <conio.h>
#include <locale.h>
#include <sslib/SSLib.h>

// Tema 8, Demo fundamental de memoria compartida.


int main(int argc, char *argv[])
{
	setlocale(LC_ALL, "Spanish"); // Previo

	bool esPrimeraInstancia = false;
	int* pcontador=NULL;
	const char* nombreMapa = "ContadorCompartido";
	HANDLE hMapa = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, nombreMapa);

	if (hMapa == NULL && GetLastError() == ERROR_FILE_NOT_FOUND) {
		hMapa = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(int), nombreMapa);
		esPrimeraInstancia = true;
	}
	CheckError(hMapa == NULL, 1, "ERROR creando o abriendo el mapa de memoria compartida");
	pcontador = (int*)MapViewOfFile(hMapa, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(*pcontador));
	CheckError(pcontador == NULL, 2, "ERROR mapeando el mapa de memoria compartida");

	printf("\nPulse la tecla ESC para terminar\n\n");
	while (true) {
		printf("Dir: 0x%p, contenido: %d \n", pcontador, *pcontador);
		Sleep(1000);
		if (_kbhit()){
			if (_getch() == 27)  // Tecla ESC
				break;
		}
		if (esPrimeraInstancia)
			(*pcontador)++;
	}
	return 0;
}