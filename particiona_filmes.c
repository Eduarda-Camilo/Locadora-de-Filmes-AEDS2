#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filmes.h"

// Lê um filme do arquivo
Filme* le_filme(FILE *arq) {
    Filme *f = malloc(sizeof(Filme));
    if (fread(f, sizeof(Filme), 1, arq) != 1) {
        free(f);
        return NULL;
    }
    return f;
}

// Salva um filme no arquivo
void salva_filme(Filme *f, FILE *arq) {
    fwrite(f, sizeof(Filme), 1, arq);
}

// Imprime dados do filme na tela
void imprime_filme(Filme *f) {
    printf("Codigo: %d\n", f->codigo);
    printf("Titulo: %s\n", f->titulo);
    printf("Diretor: %s\n", f->diretor);
    printf("Ano: %d\n", f->ano);
    printf("Genero: %s\n", f->genero);
    printf("Codigo Funcionario: %d\n", f->codigo_funcionario);
}

// Encontra o filme com menor código não congelado
int menor_nao_congelado(Filme **mem, int *congelado, int tamanho) {
    int idx_menor = -1;
    for (int i = 0; i < tamanho; i++) {
        if (!congelado[i] && mem[i] != NULL) {
            if (idx_menor == -1 || mem[i]->codigo < mem[idx_menor]->codigo) {
                idx_menor = i;
            }
        }
    }
    return idx_menor;
}

// SELEÇÃO POR SUBSTITUIÇÃO - Cria partições ordenadas
int selecao_por_substituicao_filmes(FILE *arq, int mem_size) {
    rewind(arq); // Volta para o início do arquivo

    // PASSO 1: PREPARAÇÃO DA MEMÓRIA - Aloca estruturas para controle
    Filme **memoria = malloc(mem_size * sizeof(Filme *)); // Array de ponteiros para filmes
    int *congelado = calloc(mem_size, sizeof(int)); // Array para marcar posições congeladas
    int qtd_particoes = 0; // Contador de partições criadas

    // PASSO 2: CARREGAMENTO INICIAL - Preenche memória com primeiros filmes
    for (int i = 0; i < mem_size; i++) {
        memoria[i] = le_filme(arq); // Lê um filme do arquivo
        if (memoria[i] == NULL) { // Se não há mais filmes
            mem_size = i; // Ajusta tamanho da memória
            break;
        }
        congelado[i] = 0; // Marca posição como não congelada
    }

    int ultimo_codigo_gravado = -1; // Controla último código gravado na partição

    // PASSO 3: LOOP PRINCIPAL - Cria partições enquanto há filmes na memória
    while (mem_size > 0) {
        // Cria nome do arquivo da nova partição
        char nome_part[30];
        sprintf(nome_part, "particao_%d.dat", qtd_particoes++);
        FILE *saida = fopen(nome_part, "wb"); // Abre arquivo para escrita binária
        if (!saida) {
            perror("Erro ao criar particao");
            break;
        }

        // PASSO 4: REINICIALIZAÇÃO - Prepara nova partição
        for (int i = 0; i < mem_size; i++)
            congelado[i] = 0; // Descongela todas as posições

        ultimo_codigo_gravado = -1; // Reset do controle de ordenação

        // PASSO 5: CONSTRUÇÃO DA PARTIÇÃO - Enquanto há filmes não congelados
        while (1) {
            // Encontra o filme com menor código não congelado
            int idx = menor_nao_congelado(memoria, congelado, mem_size);
            if (idx == -1) break; // Se todos estão congelados, partição terminou

            // PASSO 6: GRAVAÇÃO - Salva o menor filme na partição
            salva_filme(memoria[idx], saida); // Grava filme no arquivo da partição
            ultimo_codigo_gravado = memoria[idx]->codigo; // Atualiza último código

            // PASSO 7: SUBSTITUIÇÃO - Lê novo filme do arquivo original
            Filme *novo = le_filme(arq);
            if (novo != NULL) { // Se há mais filmes no arquivo
                // Verifica se novo filme quebra a ordenação
                if (novo->codigo < ultimo_codigo_gravado)
                    congelado[idx] = 1; // Congela posição se quebra ordenação

                // Substitui filme na memória
                free(memoria[idx]); // Libera filme antigo
                memoria[idx] = novo; // Coloca filme novo
            } else { // Se não há mais filmes no arquivo
                // PASSO 8: REMOÇÃO - Remove posição da memória
                free(memoria[idx]); // Libera filme
                // Desloca elementos para preencher lacuna
                for (int j = idx + 1; j < mem_size; j++) {
                    memoria[j-1] = memoria[j]; // Move ponteiro
                    congelado[j-1] = congelado[j]; // Move flag de congelamento
                }
                mem_size--; // Reduz tamanho da memória
            }
        }

        fclose(saida); // Fecha arquivo da partição
    }

    // PASSO 9: LIMPEZA - Libera memória alocada
    for (int i = 0; i < mem_size; i++) {
        free(memoria[i]); // Libera cada filme
    }
    free(memoria); // Libera array de ponteiros
    free(congelado); // Libera array de flags

    return qtd_particoes; // Retorna quantidade de partições criadas
}

// IMPRIME PARTIÇÕES - Mostra conteúdo de todas as partições criadas
void imprime_particoes_filmes(int qtd_particoes) {
    char nome[30]; // Buffer para nome do arquivo

    // PASSO 1: LOOP POR PARTIÇÕES - Percorre cada partição criada
    for (int i = 0; i < qtd_particoes; i++) {
        // Constrói nome do arquivo da partição
        sprintf(nome, "particao_%d.dat", i);
        
        // Abre arquivo da partição para leitura
        FILE *f = fopen(nome, "rb");
        if (!f) {
            printf("Erro ao abrir %s\n", nome);
            continue; // Pula para próxima partição se erro
        }

        // PASSO 2: CABEÇALHO - Mostra título da partição
        printf("\n=========== PARTICAO %d ===========\n", i);
        
        // PASSO 3: LEITURA E EXIBIÇÃO - Lê e mostra todos os filmes da partição
        Filme *v;
        while ((v = le_filme(f)) != NULL) { // Lê filme por filme
            imprime_filme(v); // Mostra dados do filme na tela
            free(v); // Libera memória do filme lido
        }

        fclose(f); // Fecha arquivo da partição
    }
}







// Estrutura para árvore de vencedores - Representa um nó da árvore
typedef struct {
    Filme *v; // Ponteiro para o filme atual da partição
    int part_idx; // Índice da partição que este nó representa
    int ativo; // Flag indicando se a partição ainda tem filmes
} NodoVencedor;

// REORGANIZA ÁRVORE DE VENCEDORES - Mantém propriedade de heap (menor na raiz)
void atualiza_arvore_vencedores(NodoVencedor *nodos, int n) {
    // PASSO 1: HEAPIFY - Percorre nós internos de baixo para cima
    for (int i = n / 2 - 1; i >= 0; i--) {
        int menor = i; // Assume que o nó atual é o menor
        int esq = 2 * i + 1; // Índice do filho esquerdo
        int dir = 2 * i + 2; // Índice do filho direito
        
        // PASSO 2: COMPARA COM FILHO ESQUERDO - Se existe e é menor
        if (esq < n && nodos[esq].ativo && nodos[menor].ativo && 
            nodos[esq].v->codigo < nodos[menor].v->codigo)
            menor = esq; // Filho esquerdo é menor
        
        // PASSO 3: COMPARA COM FILHO DIREITO - Se existe e é menor
        if (dir < n && nodos[dir].ativo && nodos[menor].ativo && 
            nodos[dir].v->codigo < nodos[menor].v->codigo)
            menor = dir; // Filho direito é menor
        
        // PASSO 4: TROCA SE NECESSÁRIO - Move menor para cima
        if (menor != i) {
            NodoVencedor tmp = nodos[i]; // Salva nó atual
            nodos[i] = nodos[menor]; // Move menor para cima
            nodos[menor] = tmp; // Coloca nó atual na posição do menor
        }
    }
}

// ÁRVORE DE VENCEDORES - Intercala partições ordenadas em arquivo final
void intercalacao_arvore_vencedores(int qtd_particoes, const char *saida_final) {
    // PASSO 1: PREPARAÇÃO - Aloca estruturas para controle das partições
    FILE **particoes = malloc(qtd_particoes * sizeof(FILE*)); // Array de ponteiros para arquivos
    NodoVencedor *nodos = malloc(qtd_particoes * sizeof(NodoVencedor)); // Array de nós da árvore
    int ativos = 0; // Contador de partições ainda ativas

    // PASSO 2: INICIALIZAÇÃO - Abre todas as partições e carrega primeiro filme
    for (int i = 0; i < qtd_particoes; i++) {
        char nome[30];
        sprintf(nome, "particao_%d.dat", i); // Constrói nome da partição
        particoes[i] = fopen(nome, "rb"); // Abre partição para leitura
        if (particoes[i]) {
            nodos[i].v = le_filme(particoes[i]); // Lê primeiro filme da partição
            nodos[i].part_idx = i; // Marca índice da partição
            nodos[i].ativo = (nodos[i].v != NULL); // Marca como ativa se tem filme
            if (nodos[i].ativo) ativos++; // Incrementa contador de ativas
        } else {
            nodos[i].v = NULL; // Sem filme se não conseguiu abrir
            nodos[i].ativo = 0; // Marca como inativa
        }
    }

    // PASSO 3: ARQUIVO DE SAÍDA - Cria arquivo final ordenado
    FILE *saida = fopen(saida_final, "wb");
    if (!saida) {
        printf("Erro ao criar arquivo de saida %s\n", saida_final);
        // Limpa recursos em caso de erro
        for (int i = 0; i < qtd_particoes; i++) if (particoes[i]) fclose(particoes[i]);
        free(particoes);
        free(nodos);
        return;
    }

    // PASSO 4: INTERCALAÇÃO - Enquanto há partições ativas
    while (ativos > 0) {
        // PASSO 5: ENCONTRA MENOR - Procura filme com menor código entre ativos
        int idx_menor = -1;
        for (int i = 0; i < qtd_particoes; i++) {
            if (nodos[i].ativo) { // Se partição está ativa
                if (idx_menor == -1 || nodos[i].v->codigo < nodos[idx_menor].v->codigo) {
                    idx_menor = i; // Atualiza índice do menor
                }
            }
        }
        if (idx_menor == -1) break; // Se não encontrou nenhum ativo, para

        // PASSO 6: GRAVA MENOR - Salva filme com menor código no arquivo final
        salva_filme(nodos[idx_menor].v, saida); // Grava filme no arquivo final
        free(nodos[idx_menor].v); // Libera memória do filme gravado
        
        // PASSO 7: ATUALIZA PARTIÇÃO - Lê próximo filme da partição
        nodos[idx_menor].v = le_filme(particoes[idx_menor]);
        if (nodos[idx_menor].v == NULL) { // Se não há mais filmes
            nodos[idx_menor].ativo = 0; // Marca partição como inativa
            ativos--; // Decrementa contador de ativas
        }
    }

    // PASSO 8: FINALIZAÇÃO - Fecha arquivos e libera memória
    fclose(saida); // Fecha arquivo final
    for (int i = 0; i < qtd_particoes; i++) if (particoes[i]) fclose(particoes[i]); // Fecha partições
    free(particoes); // Libera array de ponteiros
    free(nodos); // Libera array de nós
    printf("Arquivo %s gerado com sucesso!\n", saida_final);
}

