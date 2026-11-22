#include "menu.h"
#include "product.h"
#include "calc.h"

extern const char* PRODUCT_FORMAT_IN;
extern const char* PRODUCT_FORMAT_OUT;

void menuCreateProd(ProductList* prodList)
{
	//int option;
	char nameCreateProd[50];
	float priceAddProd;
	int maxQuantityAddProd;
	int quantityAddProd;

#ifdef _WIN32
	system("cls");
	printf("Enter product name: ");
	scanf_s(" %[^\n]", nameCreateProd, 50);
	printf("Enter product price: ");
	scanf_s(" %f", &priceAddProd);
	printf("Enter product max stock quantity: ");
	scanf_s(" %d", &maxQuantityAddProd);
	printf("Enter product quantity: ");
	scanf_s(" %d", &quantityAddProd);
#else
	system("clear");
	printf("Enter product name: ");
	scanf(" %49[^\n]", nameCreateProd);
	printf("Enter product price: ");
	scanf(" %f", &priceAddProd);
	printf("Enter product max stock quantity: ");
	scanf(" %d", &maxQuantityAddProd);
	printf("Enter product quantity: ");
	scanf(" %d", &quantityAddProd);
#endif
	
	criarProdList(prodList, nameCreateProd, priceAddProd, maxQuantityAddProd, quantityAddProd);
}

/*void menuDeleteProd(ProductList* prodList, int idProd) // parametro tipo arquivo ponteiro, ponteiro de inteiro (para caso o progama esteja rodando)  
{
	int option;
	int newProd;

	removerProdList(prodList, idProd);

#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}*/

void menuAddRmvProd(ProductList* prodList, int idProd)
{
	int isAdd;
	int amount;

#ifdef _WIN32
	system("cls");
	printf("Enter 1 to add quantity or 0 to remove quantity: ");
	scanf_s("%d", &isAdd);
	printf("Enter the amount: ");
	scanf_s("%d", &amount);
#else
	system("clear");
	printf("Enter 1 to add quantity or 0 to remove quantity: ");
	scanf("%d", &isAdd);
	printf("Enter the amount: ");
	scanf("%d",&amount);
#endif

	addRmvProdList(prodList, idProd, amount, isAdd);
}

/*void menuCheckProd(ProductList* prodList, const char* name)
{
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif

	checkProdList(prodList, name);
}*/

/*void menuListProd(ProductList* prodList)
{
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif

	printProdList(prodList);
}*/

void menu(FILE* file, int* isRunning)
{
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif

	ProductList* prodList = alocProdList();
	if (!prodList)
	{
		*isRunning = 0;
		return;
	}
	if (!salvarProdutos(file, prodList))
	{
		printf("Error loading products from file!\n");
		*isRunning = 0;
		freeProdList(prodList);
		return;
	}
	printProdList(prodList);

	int option;
	int idProd;
	char name[50];

	while (*isRunning)
	{
		printf("1) Create a product\n");
		printf("2) Delete a product\n");
		printf("3) Check a product amount\n");
		printf("4) Add/Remove product quantity\n");
		printf("5) List existing products\n");
		printf("6) Calculate average cost of a product by name\n");
		printf("0) Exit program\n");
		printf("Select an option: ");
#ifdef _WIN32
		scanf_s("%d", &option);
#else
		scanf("%d", &option);
#endif
		switch (option)
		{
		case 1:
			menuCreateProd(prodList);
			break;
		case 2:
#ifdef _WIN32
			system("cls");
			printf("Enter the desired product ID: ");
			scanf_s("%d", &idProd);
#else
			system("clear");
			printf("Enter the desired product ID: ");
			scanf("%d", &idProd);
#endif

			removerProdList(prodList, idProd);

#ifdef _WIN32
			system("cls");
#else
			system("clear");
#endif
			break;
		case 3:
#ifdef _WIN32
			system("cls");
			printf("Enter the desired product name: ");
			scanf_s(" %[^\n]", name, 50);
			system("cls");
#else
			system("clear");
			printf("Enter the desired product name: ");
			scanf(" %49[^\n]", name);
			system("clear");
#endif
			checkProdList(prodList, name);
			break;
		case 4:
#ifdef _WIN32
			system("cls");
			printf("Enter the desired product ID: ");
			scanf_s("%d", &idProd);
#else
			system("clear");
			printf("Enter the desired product ID: ");
			scanf("%d", &idProd);
#endif
			menuAddRmvProd(prodList, idProd);
			break;
		case 5:
#ifdef _WIN32
			system("cls");
#else
			system("clear");
#endif
			printProdList(prodList);
			break;
		case 6:
			printf("Enter the desired product name: ");
#ifdef _WIN32
			scanf_s(" %[^\n]", name, 50);
#else
			scanf(" %49[^\n]", name);
#endif
			float avgCost = custoMedioEstoqueNome(prodList, name);
			if (avgCost > 0.0f)
				printf("Average cost of product '%s': $%.2f\n", name, avgCost);
			break;
		case 0:
			*isRunning = 0;
			break;
		default:
			printf("Invalid Operation! Try again.\n");
			break;
		}
	}
	freeProdList(prodList);
}