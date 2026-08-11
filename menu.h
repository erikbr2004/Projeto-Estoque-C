#pragma once

#include <stdio.h>
#include <stdlib.h>
#include "product.h"

void menuCreateProd(ProductList* prodList);					// Função para criar um novo produto no arquivo
void menuDeleteProd(ProductList* prodList, int idProd);		// Função para excluir um produto do arquivo
void menuAddRmvProd(ProductList* prodList, int idProd);		// Função para adicionar ou remover quantidade de um produto no arquivo
void menuCheckProd(ProductList* prodList, const char* name);// Função para verificar detalhes de um produto no arquivo
void menuListProd(ProductList* prodList);					// Função para listar todos os produtos do arquivo
void menu(FILE* file, int* isRunning);						// Função do menu principal para gerenciar as escolhas do usuário
