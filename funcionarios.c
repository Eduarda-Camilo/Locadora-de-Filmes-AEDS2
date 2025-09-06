#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "funcionarios.h"

void adicionarFuncionario() {
    Funcionario novo;
    printf("\n--- Cadastro de Funcionario ---\n");
    printf("Codigo: ");
    scanf("%d", &novo.codigo);
    getchar();

    if (buscaBinariaFuncionario(novo.codigo) != -1) {
        printf("Ja existe um funcionario com este codigo!\n");
        return;
    }

    printf("Nome: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';
    printf("Idade: ");
    scanf("%d", &novo.idade);
    getchar();

    FILE *file = fopen("funcionarios.dat", "ab");
    if (!file) {
        printf("Erro ao abrir arquivo!\n");
        return;
    }
    fwrite(&novo, sizeof(Funcionario), 1, file);
    fclose(file);
    printf("Funcionario cadastrado com sucesso!\n");
}

void listarFuncionarios() {
    FILE *file = fopen("funcionarios.dat", "rb");
    if (!file) {
        printf("Nenhum funcionario cadastrado.\n");
        return;
    }

    printf("\n--- Lista de Funcionarios ---\n");
    Funcionario f;
    int i = 1;
    while (fread(&f, sizeof(Funcionario), 1, file)) {
        printf("%d) Codigo: %d | Nome: %s | Idade: %d\n", i++, f.codigo, f.nome, f.idade);
    }
    fclose(file);
}

void removerFuncionario() {
    int codigo;
    printf("Informe o codigo a remover: ");
    scanf("%d", &codigo);
    getchar();

    FILE *orig = fopen("funcionarios.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!orig || !temp) {
        printf("Erro ao abrir arquivos.\n");
        return;
    }

    Funcionario f;
    int removido = 0;
    while (fread(&f, sizeof(Funcionario), 1, orig)) {
        if (f.codigo != codigo) {
            fwrite(&f, sizeof(Funcionario), 1, temp);
        } else {
            removido = 1;
        }
    }

    fclose(orig);
    fclose(temp);

    remove("funcionarios.dat");
    rename("temp.dat", "funcionarios.dat");

    if (removido)
        printf("Funcionario removido com sucesso!\n");
    else
        printf("Funcionario nao encontrado.\n");
}

int buscaSequencialFuncionario(int codigo) {
    FILE *file = fopen("funcionarios.dat", "rb");
    if (!file) return -1;

    Funcionario f;
    int index = 0;
    while (fread(&f, sizeof(Funcionario), 1, file)) {
        if (f.codigo == codigo) {
            fclose(file);
            return index;
        }
        index++;
    }
    fclose(file);
    return -1;
}

int buscaBinariaFuncionario(int codigo) {
    FILE *file = fopen("funcionarios.dat", "rb");
    if (!file) return -1;

    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    int total = tamanho / sizeof(Funcionario);

    int inicio = 0;
    int fim = total - 1;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;

        Funcionario f;
        fseek(file, meio * sizeof(Funcionario), SEEK_SET);
        fread(&f, sizeof(Funcionario), 1, file);

        if (codigo == f.codigo) {
            fclose(file);
            return meio;
        }
        if (codigo < f.codigo) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }

    fclose(file);
    return -1;
}

void ordenarFuncionariosPorCodigo() {
    FILE *file = fopen("funcionarios.dat", "rb");
    if (!file) {
        printf("Arquivo de funcionarios nao encontrado!\n");
        return;
    }

    fseek(file, 0, SEEK_END);
    long total = ftell(file) / sizeof(Funcionario);
    fclose(file);

    if (total == 0) {
        printf("Nenhum funcionario para ordenar.\n");
        return;
    }

    FILE *original = fopen("funcionarios.dat", "rb+");
    if (!original) {
        printf("Erro ao abrir arquivo para ordenacao!\n");
        return;
    }

    Funcionario f1, f2;
    int trocou;
    
    do {
        trocou = 0;
        rewind(original);
        
        for (int i = 0; i < total - 1; i++) {
            fseek(original, i * sizeof(Funcionario), SEEK_SET);
            fread(&f1, sizeof(Funcionario), 1, original);
            fread(&f2, sizeof(Funcionario), 1, original);
            
            if (f1.codigo > f2.codigo) {
                fseek(original, i * sizeof(Funcionario), SEEK_SET);
                fwrite(&f2, sizeof(Funcionario), 1, original);
                fwrite(&f1, sizeof(Funcionario), 1, original);
                trocou = 1;
            }
        }
    } while (trocou);

    fclose(original);
    printf("Funcionarios ordenados por codigo!\n");
}

int buscarFuncionarioPorIndice(int indice, Funcionario *f) {
    FILE *file = fopen("funcionarios.dat", "rb");
    if (!file) return -1;

    fseek(file, indice * sizeof(Funcionario), SEEK_SET);
    if (fread(f, sizeof(Funcionario), 1, file) != 1) {
        fclose(file);
        return -1;
    }
    fclose(file);
    return 0;
}

// GERA FUNCIONÁRIOS ALEATÓRIOS - Cria base desordenada para testes
void gerarFuncionariosAleatorios(int quantidade) {
    FILE *file = fopen("funcionarios.dat", "ab");
    if (!file) {
        printf("Erro ao abrir arquivo.\n");
        return;
    }

    const char *nomes[] = {"Ana", "Bruno", "Carlos", "Daniela", "Eduardo", "Fernanda", "Gabriel", "Helena", "Igor", "Juliana"};
    const char *sobrenomes[] = {"Silva", "Santos", "Oliveira", "Souza", "Costa"};
    int totalNomes = sizeof(nomes) / sizeof(nomes[0]);
    int totalSobrenomes = sizeof(sobrenomes) / sizeof(sobrenomes[0]);

    srand(time(NULL));
    int gerados = 0;

    while (gerados < quantidade) {
        Funcionario f;
        f.codigo = 1 + rand() % 999999; // Codigos entre 1 e 999999

        if (buscaBinariaFuncionario(f.codigo) != -1) continue;

        snprintf(f.nome, sizeof(f.nome), "%s %s", nomes[rand() % totalNomes], sobrenomes[rand() % totalSobrenomes]);
        f.idade = 18 + rand() % 43;

        fwrite(&f, sizeof(Funcionario), 1, file);
        gerados++;
    }

    fclose(file);
    printf("%d funcionarios gerados com sucesso!\n", quantidade);
}

int contarFuncionarios() {
    FILE *file = fopen("funcionarios.dat", "rb");
    if (!file) return 0;
    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    fclose(file);
    return tamanho / sizeof(Funcionario);
}
