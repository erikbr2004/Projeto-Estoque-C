#pragma once

#include <stdio.h>
#include <stdlib.h>

typedef struct product {
	int id;
	char name[50];
	float price;
	int maxQuantity;
	int quantity;
	struct product* next;
	struct product* prev;
} Product;

typedef struct productList {
	Product* start;
	Product* end;
	size_t size;
} ProductList;

char* my_strupr(char* str);

ProductList* alocProdList();	// Função para criar uma lista de produtos vazia
int verifyProdList(ProductList* prodList);	// Função para verificar se a lista de produtos foi criada corretamente

int insereProdList(ProductList* prodList, Product prod);	// Função para inserir um produto na lista de produtos
int salvarProdutos(FILE* file, ProductList* prodList);	// Função para salvar produtos de um arquivo em uma lista na heap
int printProdList(ProductList* prodList);	// Função para imprimir todos os produtos de uma lista

int criarProdList(ProductList* prodList, char* name, float price, int maxQuantity, int quantity);	// Função para criar um produto e inseri-lo na lista
int isIdInList(ProductList* prodList, int id); // Função para verificar se um ID já existe na lista
int criarProdIdList(ProductList* prodList, int id, char* name, float price, int maxQuantity, int quantity);
int removerProdList(ProductList* prodList, int idProd);		// Função para remover um produto da lista com base no ID especificado
int addRmvProdList(ProductList* prodList, int idProd, int amount, int isAdd);	// Função para adicionar ou remover uma quantidade específica de um produto na lista
int checkProdList(ProductList* prodList, const char* name);		// Função para verificar e exibir informações sobre um produto
void freeProdList(ProductList* list);	// Função para remover todos os nós da lista e a lista

// TODO: Remove from list, verify and fix memory leaks, add search function, create product, create product with id.

// ---------- DEPRECATED ----------
//void createProd(FILE* file, char* nameProd, float priceProd, int maxQuantityProd, int quantityProd);	// Função para criar uma nova entrada de produto em um arquivo
//void deleteProd(FILE* file, int idProd);	// Função para excluir um produto do arquivo com base no ID especificado
//void addRmvProd(FILE* file, int idProd);	// Função para adicionar ou remover uma quantidade específica de um produto
//void checkProd(FILE* file, int idProd);		// Função para verificar e exibir informações sobre um produto com um determinado ID em um arquivo
//void listOfProd(FILE* file);	// Função para listar todos os produtos de um arquivo
