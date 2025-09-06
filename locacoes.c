#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "locacoes.h"
#include "funcionarios.h"
#include "filmes.h"

void criarLocacao() {
    Locacao nova;
    printf("\n--- Criar Nova Locacao ---\n");

    printf("Codigo do funcionario: ");
    scanf("%d", &nova.codigo_funcionario);
    getchar();

    int idx_func = buscaBinariaFuncionario(nova.codigo_funcionario);
    if (idx_func == -1) {
        printf("Funcionario nao encontrado!\n");
        return;
    }

    printf("Codigo do filme: ");
    scanf("%d", &nova.codigo_filme);
    getchar();

    int idx_filme = buscaBinariaFilme(nova.codigo_filme);
    if (idx_filme == -1) {
        printf("Filme nao encontrado!\n");
        return;
    }

    FILE *file = fopen("locacoes.dat", "rb");
    if (file) {
        Locacao l;
        while (fread(&l, sizeof(Locacao), 1, file)) {
            if (l.codigo_filme == nova.codigo_filme &&
                strcmp(l.status, "ATIVA") == 0) {
                printf("Filme ja esta em locacao ativa!\n");
                fclose(file);
                return;
            }
        }
        fclose(file);
    }

    printf("Data de inicio (DD/MM/AAAA): ");
    fgets(nova.data_inicio, sizeof(nova.data_inicio), stdin);
    nova.data_inicio[strcspn(nova.data_inicio, "\n")] = '\0';

    printf("Data de fim (DD/MM/AAAA): ");
    fgets(nova.data_fim, sizeof(nova.data_fim), stdin);
    nova.data_fim[strcspn(nova.data_fim, "\n")] = '\0';

    strcpy(nova.status, "ATIVA");

    FILE *arquivo = fopen("locacoes.dat", "ab");
    if (!arquivo) {
        printf("Erro ao abrir arquivo de locacoes!\n");
        return;
    }
    fwrite(&nova, sizeof(Locacao), 1, arquivo);
    fclose(arquivo);

    printf("Locacao criada com sucesso!\n");
}

void finalizarLocacao() {
    int codigo_func, codigo_filme;
    printf("\n--- Finalizar Locacao ---\n");
    printf("Codigo do funcionario: ");
    scanf("%d", &codigo_func);
    getchar();

    printf("Codigo do filme: ");
    scanf("%d", &codigo_filme);
    getchar();

    int idx = buscaBinariaLocacao(codigo_func, codigo_filme);
    if (idx == -1) {
        printf("Locacao ativa nao encontrada!\n");
        return;
    }

    FILE *file = fopen("locacoes.dat", "rb+");
    if (!file) {
        printf("Erro ao abrir arquivo de locacoes!\n");
        return;
    }

    Locacao l;
    fseek(file, idx * sizeof(Locacao), SEEK_SET);
    fread(&l, sizeof(Locacao), 1, file);

    if (strcmp(l.status, "ATIVA") != 0) {
        printf("Locacao nao esta ativa!\n");
        fclose(file);
        return;
    }

    strcpy(l.status, "FINALIZADA");
    fseek(file, idx * sizeof(Locacao), SEEK_SET);
    fwrite(&l, sizeof(Locacao), 1, file);
    fclose(file);

    printf("Locacao finalizada com sucesso!\n");
}

void listarLocacoes() {
    printf("\n--- Lista de Todas as Locacoes ---\n");
    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) {
        printf("Nenhuma locacao cadastrada.\n");
        return;
    }

    Locacao l;
    int i = 1;
    while (fread(&l, sizeof(Locacao), 1, file)) {
        printf("%d) Codigo Func: %d | Codigo Filme: %d | Inicio: %s | Fim: %s | Status: %s\n",
               i++,
            l.codigo_funcionario,
            l.codigo_filme,
            l.data_inicio,
            l.data_fim,
            l.status);
    }
    fclose(file);
}

void listarLocacoesPorFuncionario() {
    int codigo;
    printf("\n--- Locacoes por Funcionario ---\n");
    printf("Codigo do funcionario: ");
    scanf("%d", &codigo);
    getchar();

    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) {
        printf("Nenhuma locacao cadastrada.\n");
        return;
    }

    int encontrou = 0;
    Locacao l;
    while (fread(&l, sizeof(Locacao), 1, file)) {
        if (l.codigo_funcionario == codigo) {
            if (!encontrou) {
                printf("Locacoes do funcionario %d:\n", codigo);
                encontrou = 1;
            }
            printf("- Codigo Filme: %d | Inicio: %s | Fim: %s | Status: %s\n",
                l.codigo_filme,
                l.data_inicio,
                l.data_fim,
                l.status);
        }
    }
    if (!encontrou) {
        printf("Nenhuma locacao encontrada para este funcionario.\n");
    }
    fclose(file);
}

void listarLocacoesPorFilme() {
    int codigo;
    printf("\n--- Locacoes por Filme ---\n");
    printf("Codigo do filme: ");
    scanf("%d", &codigo);
    getchar();

    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) {
        printf("Nenhuma locacao cadastrada.\n");
        return;
    }

    int encontrou = 0;
    Locacao l;
    while (fread(&l, sizeof(Locacao), 1, file)) {
        if (l.codigo_filme == codigo) {
            if (!encontrou) {
                printf("Locacoes do filme %d:\n", codigo);
                encontrou = 1;
            }
            printf("- Codigo: %d | Inicio: %s | Fim: %s | Status: %s\n",
                l.codigo_funcionario,
                l.data_inicio,
                l.data_fim,
                l.status);
        }
    }
    if (!encontrou) {
        printf("Nenhuma locacao encontrada para este filme.\n");
    }
    fclose(file);
}

void ordenarLocacoesPorData() {
    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) {
        printf("Arquivo de locacoes nao encontrado!\n");
        return;
    }

    fseek(file, 0, SEEK_END);
    long total = ftell(file) / sizeof(Locacao);
    fclose(file);

    if (total == 0) {
        printf("Nenhuma locacao para ordenar.\n");
        return;
    }

    FILE *original = fopen("locacoes.dat", "rb+");
    if (!original) {
        printf("Erro ao abrir arquivos!\n");
        return;
    }

    Locacao l1, l2;
    int trocou;

    do {
        trocou = 0;
        rewind(original);

        for (int i = 0; i < total - 1; i++) {
            fseek(original, i * sizeof(Locacao), SEEK_SET);
            fread(&l1, sizeof(Locacao), 1, original);
            fread(&l2, sizeof(Locacao), 1, original);

            if (strcmp(l1.data_inicio, l2.data_inicio) > 0) {
                fseek(original, i * sizeof(Locacao), SEEK_SET);
                fwrite(&l2, sizeof(Locacao), 1, original);
                fwrite(&l1, sizeof(Locacao), 1, original);
                trocou = 1;
            }
        }
    } while (trocou);

    fclose(original);
    printf("Locacoes ordenadas por data!\n");
}

void ordenarLocacoesPorCodigoFuncionarioFilme() {
    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) {
        printf("Arquivo de locacoes nao encontrado!\n");
        return;
    }

    fseek(file, 0, SEEK_END);
    long total = ftell(file) / sizeof(Locacao);
    fclose(file);

    if (total == 0) {
        printf("Nenhuma locacao para ordenar.\n");
        return;
    }

    FILE *original = fopen("locacoes.dat", "rb+");
    if (!original) {
        printf("Erro ao abrir arquivos!\n");
        return;
    }

    Locacao l1, l2;
    int trocou;

    do {
        trocou = 0;
        rewind(original);

        for (int i = 0; i < total - 1; i++) {
            fseek(original, i * sizeof(Locacao), SEEK_SET);
            fread(&l1, sizeof(Locacao), 1, original);
            fread(&l2, sizeof(Locacao), 1, original);

            int cmpCodigo = l1.codigo_funcionario - l2.codigo_funcionario;
            int cmpFilme = l1.codigo_filme - l2.codigo_filme;

            if (cmpCodigo > 0 || (cmpCodigo == 0 && cmpFilme > 0)) {
                fseek(original, i * sizeof(Locacao), SEEK_SET);
                fwrite(&l2, sizeof(Locacao), 1, original);
                fwrite(&l1, sizeof(Locacao), 1, original);
                trocou = 1;
            }
        }
    } while (trocou);

    fclose(original);
    printf("Locacoes ordenadas por codigo funcionario e filme!\n");
}

int buscaSequencialLocacao(int codigo_func, int codigo_filme) {
    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) return -1;

    Locacao l;
    int index = 0;
    while (fread(&l, sizeof(Locacao), 1, file)) {
        if (l.codigo_funcionario == codigo_func &&
            l.codigo_filme == codigo_filme) {
            fclose(file);
            return index;
        }
        index++;
    }
    fclose(file);
    return -1;
}

int buscaBinariaLocacao(int codigo_func, int codigo_filme) {
    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) return -1;

    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    int total = tamanho / sizeof(Locacao);

    int inicio = 0;
    int fim = total - 1;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;

        Locacao l;
        fseek(file, meio * sizeof(Locacao), SEEK_SET);
        fread(&l, sizeof(Locacao), 1, file);

        int cmpCodigo = codigo_func - l.codigo_funcionario;
        int cmpFilme = codigo_filme - l.codigo_filme;

        if (cmpCodigo == 0 && cmpFilme == 0) {
            fclose(file);
            return meio;
        }

        if (cmpCodigo < 0 || (cmpCodigo == 0 && cmpFilme < 0)) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }
    fclose(file);
    return -1;
}

// GERA LOCAÇÕES ALEATÓRIAS - Cria base desordenada para testes
void gerarLocacoesAleatorias(int quantidade) {
    if (quantidade <= 0) return;

    int totalFuncionarios = contarFuncionarios();
    int totalFilmes = contarFilmes();

    if (totalFuncionarios == 0 || totalFilmes == 0) {
        printf("Nao existem funcionarios ou filmes cadastrados para gerar locacoes.\n");
        return;
    }

    FILE *file = fopen("locacoes.dat", "ab");
    if (!file) {
        printf("Erro ao abrir arquivo de locacoes!\n");
        return;
    }

    srand(time(NULL));
    int criadas = 0;

    for (int i = 0; i < quantidade; i++) {
        Locacao nova;

        int idxFunc = rand() % totalFuncionarios;
        Funcionario f;
        if (buscarFuncionarioPorIndice(idxFunc, &f) == -1) {
            printf("Erro ao carregar funcionario para locacao aleatoria.\n");
            continue;
        }
        nova.codigo_funcionario = f.codigo;

        int idxFilme = rand() % totalFilmes;
        Filme filme;
        if (buscarFilmePorIndice(idxFilme, &filme) == -1) {
            printf("Erro ao carregar filme para locacao aleatoria.\n");
            continue;
        }
        nova.codigo_filme = filme.codigo;

        int ocupado = 0;
        FILE *check = fopen("locacoes.dat", "rb");
        if (check) {
            Locacao l;
            while (fread(&l, sizeof(Locacao), 1, check)) {
                if (l.codigo_filme == nova.codigo_filme &&
                    strcmp(l.status, "ATIVA") == 0) {
                    ocupado = 1;
                    break;
                }
            }
            fclose(check);
        }
        if (ocupado) {
            i--;
            continue;
        }

        int dia_inicio = 1 + rand() % 28;
        int mes_inicio = 1 + rand() % 12;
        int ano_inicio = 2023;
        sprintf(nova.data_inicio, "%02d/%02d/%d", dia_inicio, mes_inicio, ano_inicio);

        int duracao = 1 + rand() % 10;
        int dia_fim = dia_inicio + duracao;
        int mes_fim = mes_inicio;
        int ano_fim = ano_inicio;
        if (dia_fim > 28) {
            dia_fim -= 28;
            mes_fim++;
            if (mes_fim > 12) {
                mes_fim = 1;
                ano_fim++;
            }
        }
        sprintf(nova.data_fim, "%02d/%02d/%d", dia_fim, mes_fim, ano_fim);

        strcpy(nova.status, "ATIVA");
        fwrite(&nova, sizeof(Locacao), 1, file);
        criadas++;
    }

    fclose(file);
    printf("%d locacoes aleatorias criadas com sucesso!\n", criadas);
}

int contarLocacoes() {
    FILE *file = fopen("locacoes.dat", "rb");
    if (!file) return 0;
    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    fclose(file);
    return tamanho / sizeof(Locacao);
}


