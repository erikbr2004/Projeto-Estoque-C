#include "product.h"
#include "action.h"
#include <string.h>

const char* PRODUCT_FORMAT_IN = "Id: %d, Name: %49[^,], Price: $%f, Max Quantity: %d, Quantity: %d\n";	// String para um formato de entrada para leitura de detalhes do produto em um arquivo
const char* PRODUCT_FORMAT_OUT = "Id: %5d, Name: %25s, Price: $%8.2f, Max Quantity: %4d, Quantity: %4d\n";    // String para um formato de saida para impressao de detalhes do produto de um arquivo

ProductList* alocProdList()
{
	ProductList* prodList = (ProductList*)malloc(sizeof(ProductList));
	if (!prodList)
	{
		printf("Memory allocation failed!\n");
		return NULL;
	}
	prodList->start = NULL;
	prodList->end = NULL;
	prodList->size = 0;
	return prodList;
}

int verifyProdList(ProductList* prodList)
{
	if (prodList)
		return 1;
	printf("Product list not initialized!\n");
	return 0;
}

int insereProdList(ProductList* prodList, Product prod)
{
	if (!verifyProdList(prodList))
		return 0;

	Product* newNode = (Product*)malloc(sizeof(Product));
	if (!newNode)
	{
		printf("Memory allocation failed!\n");
		return 0;
	}
#ifdef _WIN32
	_strupr_s(prod.name, 50);
#else
	my_strupr(prod.name);
#endif

	*newNode = prod;
	newNode->next = NULL;
	if (prodList->start == NULL) // Lista vazia
	{
		newNode->prev = NULL;
		prodList->start = newNode;
		prodList->end = newNode;
		prodList->size += 1;
		return 1;
	}
	newNode->prev = prodList->end;
	prodList->end->next = newNode;
	prodList->end = newNode;
	prodList->size += 1;
	return 1;
}

int salvarProdutos(FILE* file, ProductList* prodList)
{
	Product prod;
	int nRead;
	rewind(file);
#ifdef _WIN32
	while ((nRead = fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity)) == 5)
	{
		if (!insereProdList(prodList, prod))
			return 0;
	}
#else
	while ((nRead = fscanf(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, &prod.price, &prod.maxQuantity, &prod.quantity)) == 5)
	{
		if (!insereProdList(prodList, prod))
			return 0;
	}
#endif
	
	return nRead == EOF;	// 1: reached end of file cleanly; 0: malformed line
}

int printProdList(ProductList* prodList)
{
	if (!verifyProdList(prodList))
		return 0;
	Product* current = prodList->start;
	while (current != NULL)
	{
		printf(PRODUCT_FORMAT_OUT, current->id, current->name, current->price, current->maxQuantity, current->quantity);
		current = current->next;
	}
	return 1;
}

int criarProdList(ProductList* prodList, char* name, float price, int maxQuantity, int quantity)
{
	if (!verifyProdList(prodList))
		return 0;

	if (quantity > maxQuantity || quantity < 0)
	{
		printf("Invalid quantity! It exceeds max quantity!\n");
		return 0;
	}

	Product prod;
#ifdef _WIN32
	if (strcpy_s(prod.name, 50, name))
	{
		printf("Failed to copy product name!\n");
		return 0;
	}
#else
	strncpy(prod.name, name, sizeof(prod.name) - 1);
	prod.name[sizeof(prod.name) - 1] = '\0';
#endif
	prod.id = (prodList->size == 0) ? 1 : prodList->end->id + 1;
	prod.price = price;
	prod.maxQuantity = maxQuantity;
	prod.quantity = quantity;
	
	if (!insereProdList(prodList, prod))
	{
		printf("Failed to create product!\n");
		return 0;
	}

	return 1;
}

int isIdInList(ProductList* prodList, int id)
{
	if (!verifyProdList(prodList))
		return 0;
	Product* current = prodList->start;
	while (current != NULL)
	{
		if (current->id == id)
			return 1; // ID found
		current = current->next;
	}
	return 0; // ID not found
}

int criarProdIdList(ProductList* prodList, int id, char* name, float price, int maxQuantity, int quantity)
{
	if (!verifyProdList(prodList))
		return 0;

	Product prod;
#ifdef _WIN32
	if (strcpy_s(prod.name, 50, name))
	{
		printf("Failed to copy product name!\n");
		return 0;
	}
#else
	strncpy(prod.name, name, sizeof(prod.name) - 1);
	prod.name[sizeof(prod.name) - 1] = '\0';
#endif

	if (isIdInList(prodList, id))
	{
		printf("ID already exists in the list!\n");
		return 0;
	}

	prod.id = id;
	prod.price = price;
	prod.maxQuantity = maxQuantity;
	prod.quantity = quantity;

	if (!insereProdList(prodList, prod))
	{
		printf("Failed to create product!\n");
		return 0;
	}

	return 1;
}

int removerProdList(ProductList* prodList, int idProd)
{
	if (!verifyProdList(prodList))
		return 0;

	Product* current = prodList->start;
	while (current != NULL)
	{
		if (current->id == idProd)
		{
			if (current->next == NULL && current->prev == NULL) // Only one element
			{
				prodList->start = NULL;
				prodList->end = NULL;
			}
			else if (current->prev == NULL) // First element
			{
				prodList->start = current->next;
				prodList->start->prev = NULL;
			}
			else if (current->next == NULL) // Last element
			{
				prodList->end = current->prev;
				prodList->end->next = NULL;
			}
			else // Middle element
			{
				current->prev->next = current->next;
				current->next->prev = current->prev;
			}
			free(current);
			prodList->size -= 1;
			return 1;
		}
		current = current->next;
	}

	printf("Product with ID %d not found in the list!\n", idProd);
	return 0;
}

int addRmvProdList(ProductList* prodList, int idProd, int amount, int isAdd)
{
	if (!verifyProdList(prodList))
		return 0;

	Product* current = prodList->start;
	while (current != NULL)
	{
		if (current->id != idProd)
		{
			current = current->next;
			continue;
		}

		if (isAdd)
		{
			if (current->quantity + amount > current->maxQuantity)
			{
				printf("Invalid amount! Product quantity will exceed max quantity!\n");
				return 0;
			}
			current->quantity += amount;
			return 1;
		}

		if (current->quantity - amount < 0)
		{
			printf("Invalid amount! Product quantity will be negative!\nProduct Amount: %d\n", current->quantity);
			return 0;
		}
		current->quantity -= amount;
		return 1;
	}

	printf("Product with ID %d not found in the list!\n", idProd);
	return 0;
}

int checkProdList(ProductList* prodList, const char* name)
{
	if (!verifyProdList(prodList))
		return 0;

	Product* current = prodList->start;
	int found = 0;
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
			printf(PRODUCT_FORMAT_OUT, current->id, current->name, current->price, current->maxQuantity, current->quantity);
			found = 1;
		}
		current = current->next;
	}

	if (!found)
	{
		printf("Product with name '%s' not found in the list!\n", name);
		return 0;
	}

	return 1;
}

void freeProdList(ProductList* list) {
    if (!list)
        return;
    Product* cur = list->start;
    while (cur) {
        Product* next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}

// ---------- DEPRECATED ----------

//void createProd(FILE* file, char* nameProd, float priceProd, int maxQuantityProd, int quantityProd)
//{
//    Product prod;
//
//    rewind(file);	// Move o cursor para o inicio do arquivo
//
//    // Le as entradas de produtos existentes para encontrar o último ID do produto
//    while (fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF);
//	prod.id++;
//
//	// Grava a nova entrada do produto no arquivo
//    fprintf(file, PRODUCT_FORMAT_OUT, prod.id, nameProd, priceProd, maxQuantityProd, quantityProd);
//}
//
//void deleteProd(FILE* file, int idProd)
//{
//    Product prod;
//
//	char check;
//    int lineToRemove = 1;
//
//    rewind(file);	// Move o cursor para o inicio do arquivo
//
//	// Procura o produto com o ID especificado
//    while (fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF && prod.id != idProd)
//    {
//        ++lineToRemove;
//    }
//
//	system("cls");
//
//    if (prod.id == idProd)   // Verifica se o produto com o ID especificado foi encontrado
//    {
//        // Solicita confirmação ao usuário
//        printf("Are you sure you want to DELETE %s (Product ID: %d) from the product list? Y/N: ", prod.name, prod.id);
//        scanf_s(" %c", &check, 1);
//
//        switch (check)
//        {
//        case 'y':
//        case 'Y':
//            // Exclusão confirmada pelo usuário, executa a exclusão
//            removeLineFromFile(file, lineToRemove);
//            printf("Product deleted successfully!");
//            Sleep(800);
//            break;
//        case 'n':
//        case 'N':
//            // O usuário optou por não excluir, informa e aborta
//            system("cls");
//            printf("Operation aborted!\n");
//            Sleep(800);
//            break;
//        default:
//            // Entrada inválida do usuário
//            printf("Invalid Operation!\n");
//            Sleep(800);
//            break;
//        }
//    }
//    else
//    {
//        // Produto com o ID especificado não encontrado
//        printf("Product with ID %d not found!\n", idProd);
//        Sleep(800);
//    }
//}
//
//void addRmvProd(FILE* file, int idProd)
//{
//    Product prod;
//
//    char check;
//    int amount;
//
//    rewind(file);   // Move o cursor para o inicio do arquivo
//
//    // Procura o produto com o ID especificado
//    while (fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF && prod.id != idProd);
//
//    if (prod.id == idProd)   // Verifica se o produto com o ID especificado foi encontrado
//    {
//        // Imprime os detalhes do produto encontrado
//        printf(PRODUCT_FORMAT_OUT, prod.id, prod.name, prod.price, prod.maxQuantity, prod.quantity);
//
//        // Solicita ao usuário a operação desejada
//        printf("Enter desired operation to be performed\nA: to add\nR: to remove\nQ: to abort\nOption: ");
//        scanf_s(" %c", &check, 1);
//
//        switch (check)
//        {
//        case 'a':
//        case 'A':
//            // Solicita ao usuário que insira o valor a ser adicionado
//            printf("Enter desired amount to add: ");
//            scanf_s(" %d", &amount);
//
//            // Verifica se adicionar a quantidade especificada excederá a quantidade máxima
//            if (prod.quantity + amount > prod.maxQuantity)
//            {
//                printf("Invalid amount! Product quantity will be bigger than product max quantity!");
//                Sleep(1200);
//                break;
//            }
//            // Chama a função addProd para realizar a adição
//            addProd(file, idProd, amount);
//            break;
//        case 'r':
//        case 'R':
//            // Solicita ao usuário que insira o valor a ser removido
//            printf("Enter desired amount to remove: ");
//            scanf_s(" %d", &amount);
//
//            // Verifica se a remoção da quantidade especificada resultará em uma quantidade negativa
//            if (prod.quantity - amount < 0)
//            {
//                printf("Invalid amount! Product quantity will be negative!");
//                Sleep(1200);
//                break;
//            }
//            // Call the rmvProd function to perform the removal
//            rmvProd(file, idProd, amount);
//            break;
//        case 'q':
//        case 'Q':
//            // Aborta a operação
//            printf("Operation aborted!");
//            Sleep(800);
//            break;
//        default:
//            // Operação inválida inserida
//            printf("Invalid operation!");
//            Sleep(1000);
//            break;
//        }
//    }
//    else
//    {
//        // Produto com o ID especificado não encontrado
//        printf("Product with ID %d not found!\n", idProd);
//        Sleep(800);
//    }
//}
//
//void checkProd(FILE* file, int idProd)
//{
//    Product prod;
//
//    rewind(file);	// Move o cursor para o inicio do arquivo
//
//    // Procura o produto com o ID especificado
//    while (fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF && prod.id != idProd);
//
//    if (prod.id == idProd)   // Verifica se o produto com o ID especificado foi encontrado
//    {
//        // Exibe informações sobre o produto encontrado
//		printf(PRODUCT_FORMAT_OUT, prod.id, prod.name, prod.price, prod.maxQuantity, prod.quantity);
//        if (prod.quantity < prod.maxQuantity * 0.37)
//        {
//            printf("The amount of %s is less than 37%% in stock!\nRestock recommended.", prod.name);
//        }
//    }
//    else
//    {
//        // Produto com o ID especificado não encontrado
//        printf("Product with ID %d not found!\n", idProd);
//        Sleep(800);
//    }
//}
//
//void listOfProd(FILE* file)
//{
//    Product prod;
//
//    rewind(file);	// Move o cursor para o inicio do arquivo
//
//    // Le e imprime cada entrada de produto até o final do arquivo
//	while (fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF)
//	{
//		printf(PRODUCT_FORMAT_OUT, prod.id, prod.name, prod.price, prod.maxQuantity, prod.quantity);	// Imprime os detalhes do produto da itereção atual
//	}
//}
