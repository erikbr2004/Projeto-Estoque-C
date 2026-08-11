#include "action.h"
#include "product.h"

extern const char* PRODUCT_FORMAT_IN; 
extern const char* PRODUCT_FORMAT_OUT;

void removeLineFromFile(FILE* file, int lineToRemove)
{
    // Cria um arquivo temporário
    FILE* tempFile;

#ifdef _WIN32
    tmpfile_s(&tempFile);
#else
    tempFile = tmpfile();
#endif

    if (tempFile == NULL)
    {
        printf("Error creating temporary file.\n");
        return;
    }

    int currentLine = 1;
    char buffer[1024];    // Cria um buffer para salvar as informações

    rewind(file);   // Volta o cursor até o inicio do arquivo

    while (fgets(buffer, sizeof(buffer), file) != NULL)     // Obtem todas as informações salvas em um buffer
    {
        // Verifica se currentLine não é a linha desejada para remover
        if (currentLine != lineToRemove)
        {
            fputs(buffer, tempFile);    // Salva informações do buffer em tempFile
        }

        currentLine++;
    }

    rewind(tempFile);   // Volta o cursor até o inicio do arquivo temporario

    rewind(file);   // Volta o cursor até o inicio do arquivo

#ifdef _WIN32
    freopen_s(&file, "product.txt", "w", file);     // Exclui todo conteúdo do arquivo sobrescrevendo ele
    freopen_s(&file, "product.txt", "r+", file);    // Reabre arquivo em modo leitura/gravação
#else
    freopen("product.txt", "w", file);
    freopen("product.txt", "r+", file);
#endif

    while (fgets(buffer, sizeof(buffer), tempFile) != NULL)     // Grava todos os dados salvos em tempFile no arquivo
    {
        fputs(buffer, file);
    }

    remove("temp.txt");

    fclose(tempFile);   // Fecha o arquivo temporário
}

void addProd(FILE* file, int idProd, int amount)
{
    // Cria um arquivo temporário
    FILE* tempFile;

#ifdef _WIN32
    tmpfile_s(&tempFile);
#else
    tempFile = tmpfile();
#endif

    if (tempFile == NULL)
    {
        printf("Error creating temporary file.\n");
        return;
    }

    Product prod;

    char buffer[1024];    // Cria um buffer para salvar as informações
    int id = 0;

    // Volta o cursor até o inicio do arquivo
    rewind(file);

    // Le cada linha do arquivo original
#ifdef _WIN32
    while (fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF)
#else
    while (fscanf(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF)
#endif
    {
        if (prod.id == idProd)    // Encontra o produto para atualizar
        {
            prod.quantity += amount;
            id = prod.id;
        }

        // Grava a linha modificada ou não modificada no arquivo temporário
        fprintf(tempFile, PRODUCT_FORMAT_OUT, prod.id, prod.name, prod.price, prod.maxQuantity, prod.quantity);
    }

    rewind(tempFile);   // Volta o cursor até o inicio do arquivo temporario

    rewind(file);   // Volta o cursor até o inicio do arquivo

#ifdef _WIN32
    freopen_s(&file, "product.txt", "w", file);     // Exclui todo conteúdo do arquivo sobrescrevendo ele
    freopen_s(&file, "product.txt", "r+", file);    // Reabre arquivo em modo leitura/gravação
#else
    freopen("product.txt", "w", file);
    freopen("product.txt", "r+", file);
#endif

    while (fgets(buffer, sizeof(buffer), tempFile) != NULL)     // Grava todos os dados salvos em tempFile no arquivo
    {
        fputs(buffer, file);
    }

    remove("temp.txt");

    fclose(tempFile);   // Fecha o arquivo temporario

    printf("Amount successfuly added to ID %d", id);
}

void rmvProd(FILE* file, int idProd, int amount)
{
    // Cria um arquivo temporario
    FILE* tempFile;

#ifdef _WIN32
    tmpfile_s(&tempFile);
#else
    tempFile = tmpfile();
#endif

    if (tempFile == NULL)
    {
        printf("Error creating temporary file.\n");
        return;
    }

    Product prod;

    char buffer[1024];
    int id = 0;

    // Voltar o cursor até o inicio do arquivo
    rewind(file);

    // Le cada linha do arquivo original
#ifdef _WIN32
    while (fscanf_s(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, 50, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF)
#else
    while (fscanf(file, PRODUCT_FORMAT_IN, &prod.id, prod.name, &prod.price, &prod.maxQuantity, &prod.quantity) != EOF)
#endif
    {
        if (prod.id == idProd)    // Encontra o produto para atualizar
        {            
            prod.quantity += amount;
            id = prod.id;
        }

        // Grava a linha modificada ou não modificada no arquivo temporário
        fprintf(tempFile, PRODUCT_FORMAT_OUT, prod.id, prod.name, prod.price, prod.maxQuantity, prod.quantity);
    }

    rewind(tempFile);   // Volta o cursor até o inicio do arquivo temporario

    rewind(file);   // Volta o cursor até o inicio do arquivo

#ifdef _WIN32
    freopen_s(&file, "product.txt", "w", file);     // Exclui todo conteúdo do arquivo sobrescrevendo ele
    freopen_s(&file, "product.txt", "r+", file);    // Reabre arquivo em modo leitura/gravação
#else
    freopen("product.txt", "w", file);
    freopen("product.txt", "r+", file);
#endif

    while (fgets(buffer, sizeof(buffer), tempFile) != NULL)     // Grava todos os dados salvos em tempFile no arquivo
    {
        fputs(buffer, file);
    }

    remove("temp.txt");

    fclose(tempFile);   // Fecha o arquivo temporario

    printf("Amount successfuly removed from ID %d", id);
}
