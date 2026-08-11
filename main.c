#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "product.h"

int main(int argc, char* argv[])
{
	FILE* file;

#ifdef _WIN32
	// Código para Windows
	if (fopen_s(&file, "product.txt", "r+"))
	{
		printf("Error opening file!");
		return EXIT_FAILURE;
	}
#else
	// Código para Linux / WSL
	file = fopen("product.txt", "r+");
	if(file == NULL)
	{
		printf("Error opening file!");
		return EXIT_FAILURE;
	}
#endif

	int run = 1;
	menu(file, &run);
	fclose(file);

	return EXIT_SUCCESS;
}