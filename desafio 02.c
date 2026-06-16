#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENTES 100

typedef struct {
    char nome[100];
    int idade;
    char sexo;
} Cliente;

int main() {
    FILE *arquivo, *relatorio;
    Cliente clientes[MAX_CLIENTES];
    char linha[200];

    int total = 0;
    int somaIdades = 0;

    int qtdM = 0, qtdF = 0;
    int somaM = 0, somaF = 0;

    // Abre o arquivo de entrada
    arquivo = fopen("clientes.csv", "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo clientes.csv!\n");
        return 1;
    }

    // Ignora o cabeçalho
    fgets(linha, sizeof(linha), arquivo);

    // Lê os dados dos clientes
    while (fgets(linha, sizeof(linha), arquivo) != NULL && total < MAX_CLIENTES) {

        sscanf(linha, "%[^,],%d,%c",
               clientes[total].nome,
               &clientes[total].idade,
               &clientes[total].sexo);

        somaIdades += clientes[total].idade;

        if (clientes[total].sexo == 'M') {
            qtdM++;
            somaM += clientes[total].idade;
        } else if (clientes[total].sexo == 'F') {
            qtdF++;
            somaF += clientes[total].idade;
        }

        total++;
    }

    fclose(arquivo);

    // Exibe relatório na tela
    printf("=================================\n");
    printf("      RELATORIO DE CLIENTES\n");
    printf("=================================\n\n");

    for (int i = 0; i < total; i++) {
        printf("Nome : %s\n", clientes[i].nome);
        printf("Idade: %d\n", clientes[i].idade);
        printf("Sexo : %c\n\n", clientes[i].sexo);
    }

    printf("=================================\n");
    printf("RESUMO\n");
    printf("=================================\n");
    printf("Total de clientes: %d\n", total);
    printf("Media geral de idade: %.2f\n",
           (float)somaIdades / total);

    printf("Quantidade Masculino (M): %d\n", qtdM);
    printf("Quantidade Feminino (F): %d\n", qtdF);

    if (qtdM > 0)
        printf("Media idade Masculino: %.2f\n",
               (float)somaM / qtdM);

    if (qtdF > 0)
        printf("Media idade Feminino: %.2f\n",
               (float)somaF / qtdF);

    // Cria o arquivo de relatório CSV
    relatorio = fopen("relatorio.csv", "w");

    if (relatorio == NULL) {
        printf("Erro ao criar o arquivo relatorio.csv!\n");
        return 1;
    }

    fprintf(relatorio, "Nome,Idade,Sexo\n");

    for (int i = 0; i < total; i++) {
        fprintf(relatorio, "%s,%d,%c\n",
                clientes[i].nome,
                clientes[i].idade,
                clientes[i].sexo);
    }

    fprintf(relatorio, "\nResumo\n");
    fprintf(relatorio, "Total de clientes,%d\n", total);
    fprintf(relatorio, "Media geral de idade,%.2f\n",
            (float)somaIdades / total);
    fprintf(relatorio, "Quantidade Masculino,%d\n", qtdM);
    fprintf(relatorio, "Quantidade Feminino,%d\n", qtdF);

    if (qtdM > 0)
        fprintf(relatorio, "Media idade Masculino,%.2f\n",
                (float)somaM / qtdM);

    if (qtdF > 0)
        fprintf(relatorio, "Media idade Feminino,%.2f\n",
                (float)somaF / qtdF);

    fclose(relatorio);

    printf("\nArquivo 'relatorio.csv' gerado com sucesso!\n");

    return 0;
}