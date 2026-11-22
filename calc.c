#include "calc.h"
#include <string.h>
#include <ctype.h>

char* my_strupr(char* str) {
	char* p = str;
	while (*p) {
		*p = (unsigned char)toupper((unsigned char)*p);
		p++;
	}
	return str;
}

float custoMedioEstoqueNome(ProductList* prodList, const char* name)
{
	if (!prodList || !name)
	{
		printf("Invalid product list or name!\n");
		return 0.0f;
	}

	Product* current = prodList->start;
	float totalCost = 0.0f;
	int totalQuantity = 0;
	while (current != NULL)
	{
		char nameBuf[50];
#ifdef _WIN32
		strncpy_s(nameBuf, sizeof(nameBuf), name, _TRUNCATE);
		_strupr_s(nameBuf, sizeof(nameBuf));
#else
		strncpy(nameBuf, name, sizeof(nameBuf) - 1);
		nameBuf[sizeof(nameBuf) - 1] = '\0';
		my_strupr(nameBuf);
#endif
		if (strcmp(current->name, nameBuf) == 0)
		{
			totalCost += current->price * current->quantity;
			totalQuantity += current->quantity;
		}
		current = current->next;
	}

	if (totalQuantity == 0)
	{
		printf("No products found with the name: %s\n", name);
		return 0.0f;
	}

	return totalCost / totalQuantity;
}
