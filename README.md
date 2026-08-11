# Projeto Estoque C

![C](https://img.shields.io/badge/C-C99-00599C?style=flat-square&logo=c&logoColor=white)
![Plataformas](https://img.shields.io/badge/plataformas-Windows%20%7C%20Linux%20%7C%20WSL-lightgrey?style=flat-square)
![Build](https://img.shields.io/badge/build-GCC%20%7C%20MSVC-orange?style=flat-square)
![Status](https://img.shields.io/badge/status-em%20desenvolvimento-yellow?style=flat-square)
![Último commit](https://img.shields.io/github/last-commit/erikbr2004/Projeto-Estoque-C?style=flat-square)
![Tamanho do repositório](https://img.shields.io/github/repo-size/erikbr2004/Projeto-Estoque-C?style=flat-square)

Sistema de controle de estoque em linha de comando, escrito em C puro (C99).
Os produtos são carregados de um arquivo texto (`product.txt`) para uma **lista
duplamente encadeada** em memória, onde todas as operações de cadastro, consulta
e movimentação acontecem.

O código é multiplataforma: compila no Windows (funções seguras da CRT da
Microsoft — `scanf_s`, `strcpy_s`, `_strupr_s`) e em Linux/WSL (equivalentes
padrão), selecionadas em tempo de compilação via `#ifdef _WIN32`.

---

## Funcionalidades

| Opção | Descrição |
| ----- | --------- |
| `1` | Criar um produto (ID gerado automaticamente) |
| `2` | Remover um produto pelo ID |
| `3` | Consultar produtos pelo nome |
| `4` | Adicionar/remover quantidade de um produto pelo ID |
| `5` | Listar todos os produtos |
| `6` | Calcular o custo médio de estoque de um produto pelo nome |
| `0` | Sair do programa |

Regras de negócio aplicadas:

- A quantidade nunca pode ficar **negativa**.
- A quantidade nunca pode ultrapassar a **quantidade máxima** (`maxQuantity`) do produto.
- Nomes de produtos são normalizados para **maiúsculas** na inserção, então as
  buscas por nome não diferenciam maiúsculas de minúsculas.

---

## Estrutura do projeto

```
main.c        Ponto de entrada: abre product.txt e chama o menu
menu.c/.h     Interface de texto, leitura das opções e entradas do usuário
product.c/.h  Modelo Product/ProductList e todas as operações sobre a lista
calc.c/.h     Cálculos de estoque (custo médio) e utilitário my_strupr
action.c/.h   Rotinas legadas de manipulação direta do arquivo texto
product.txt   Base de dados dos produtos (texto, um produto por linha)
```

### Modelo de dados

```c
typedef struct product {
    int    id;
    char   name[50];
    float  price;
    int    maxQuantity;
    int    quantity;
    struct product* next;
    struct product* prev;
} Product;

typedef struct productList {
    Product* start;
    Product* end;
    size_t   size;
} ProductList;
```

### Formato do `product.txt`

Cada linha segue exatamente o formato definido em `PRODUCT_FORMAT_OUT`
(`product.c`):

```
Id:     1, Name:                    Banana, Price: $   14.00, Max Quantity:   30, Quantity:   23
Id:     2, Name:                      Rice, Price: $   12.00, Max Quantity:   50, Quantity:   16
```

O arquivo precisa existir antes da execução — o programa o abre em modo `r+` e
encerra com erro caso não o encontre.

---

## Como compilar e executar

### Linux / WSL (GCC)

```bash
gcc -std=c99 -Wall -Wextra -o program main.c menu.c product.c calc.c action.c && ./program
```

### Windows (MinGW / GCC)

```bash
gcc -std=c99 -Wall -Wextra -o program.exe main.c menu.c product.c calc.c action.c
```

### Windows (Visual Studio)

Crie um projeto de console C/C++, adicione todos os `.c` e `.h` ao projeto e
compile normalmente (F5). As variantes `_s` já são usadas em `_WIN32`, portanto
não é necessário definir `_CRT_SECURE_NO_WARNINGS`.

> O programa lê `product.txt` do **diretório de trabalho atual**. No Visual
> Studio, garanta que o arquivo esteja no diretório do projeto ou ajuste o
> diretório de trabalho nas propriedades de depuração.

---

## Limitações conhecidas

- **As alterações não são persistidas.** A lista é carregada do `product.txt` no
  início, mas nenhuma operação grava de volta no arquivo — ao sair, tudo o que
  foi criado, removido ou movimentado é perdido. Falta uma função de gravação
  chamada antes do `free(prodList)` em `menu()`.
- **Vazamento de memória na saída.** `menu()` libera apenas a struct
  `ProductList`; os nós `Product` da lista nunca são liberados.
- `action.c` contém a implementação antiga baseada em manipulação direta do
  arquivo e **não é usada** pelo fluxo atual. `rmvProd()` inclusive soma em vez
  de subtrair a quantidade.
- Não há validação da entrada numérica: um valor não numérico no menu deixa o
  `scanf` em laço infinito.
- `checkProdList()` sempre reporta "não encontrado" ao final, mesmo tendo
  impresso produtos correspondentes, porque testa `current == NULL` depois de
  percorrer a lista inteira.
- `criarProdIdList()` (criação com ID informado) está implementada, mas não é
  exposta no menu.

## Próximos passos

- Salvar a lista em `product.txt` ao sair
- Liberar todos os nós da lista (`freeProdList`)
- Função de busca genérica
- Curva ABC (`TODO` em `calc.h`)
- Validação robusta das entradas do usuário
