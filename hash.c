#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "hash.h"
#include "filmes.h"

// FUNÇÃO HASH - Calcula índice na tabela baseado no código do filme
int hash(int codigo) {
    // PASSO 1: CÁLCULO DO ÍNDICE - Usa módulo para garantir índice válido
    return codigo % TABLE_SIZE; // Retorna resto da divisão (0 a TABLE_SIZE-1)
}

// INICIALIZA TABELA HASH - Cria tabela vazia com todos os slots livres
void initTabela(FILE *tabHash) {
    // PASSO 1: PREPARAÇÃO - Cria slot vazio padrão
    estHash slot;
    slot.posArq = EMPTY_POS; // Posição vazia no arquivo
    slot.prox = EMPTY_POS; // Sem próximo elemento
    slot.codigo = EMPTY_POS; // Sem código
    
    // PASSO 2: POSICIONAMENTO - Volta para início do arquivo
    rewind(tabHash);
    
    // PASSO 3: PREENCHIMENTO - Escreve slot vazio em todas as posições
    for (int i = 0; i < TABLE_SIZE; i++) {
        fwrite(&slot, sizeof(estHash), 1, tabHash); // Grava slot vazio
    }
}
// INSERE FILME - Adiciona filme na tabela hash com encadeamento externo
bool insereFilme(FILE *arqFilmes, FILE *tabHash, TFilme *f) {
    // PASSO 1: VALIDAÇÃO - Verifica se filme é válido
    if (f == NULL) return false; 

    // PASSO 2: VERIFICAÇÃO DE DUPLICATA - Checa se código já existe
    TFilme tmp;
    if (buscaFilme(arqFilmes, tabHash, f->codigo, &tmp))
        return false; // Filme já existe, não insere

    // PASSO 3: GRAVAÇÃO NO ARQUIVO - Salva filme no final do arquivo
    fseek(arqFilmes, 0, SEEK_END); // Vai para final do arquivo
    int nova_pos = ftell(arqFilmes) / sizeof(TFilme); // Calcula posição do novo filme

    f->prox = -1; // Inicializa ponteiro para próximo
    f->ocupado = true; // Marca como ocupado
    fwrite(f, sizeof(TFilme), 1, arqFilmes); // Grava filme no arquivo

    // PASSO 4: CÁLCULO DO ÍNDICE - Determina posição na tabela hash
    int idx = hash(f->codigo); // Calcula índice usando função hash
    estHash slot;

    // PASSO 5: LEITURA DO SLOT - Lê slot da tabela hash
    fseek(tabHash, idx * sizeof(estHash), SEEK_SET);
    fread(&slot, sizeof(estHash), 1, tabHash);

    // PASSO 6: INSERÇÃO SEM COLISÃO - Se slot está vazio
    if (slot.posArq == EMPTY_POS) {
        slot.codigo = f->codigo; // Armazena código
        slot.posArq = nova_pos; // Armazena posição no arquivo
        slot.prox = -1; // Sem próximo elemento
        fseek(tabHash, idx * sizeof(estHash), SEEK_SET);
        fwrite(&slot, sizeof(estHash), 1, tabHash); // Atualiza slot na tabela
        return true;
    }

    // PASSO 7: INSERÇÃO COM COLISÃO - Se slot já tem elementos (encadeamento)
    int pos_atual = slot.posArq; // Posição do primeiro elemento
    int pos_anterior = pos_atual; // Posição anterior para atualizar ponteiro
    TFilme atual_f;

    // PASSO 8: NAVEGAÇÃO NA LISTA - Percorre lista encadeada até o final
    while (pos_atual != -1) {
        fseek(arqFilmes, pos_atual * sizeof(TFilme), SEEK_SET);
        fread(&atual_f, sizeof(TFilme), 1, arqFilmes); // Lê filme atual
        pos_anterior = pos_atual; // Salva posição anterior
        pos_atual = atual_f.prox; // Vai para próximo elemento
    }

    // PASSO 9: ATUALIZAÇÃO DO ENCADEAMENTO - Adiciona novo filme ao final da lista
    atual_f.prox = nova_pos; // Último elemento aponta para novo filme
    fseek(arqFilmes, pos_anterior * sizeof(TFilme), SEEK_SET);
    fwrite(&atual_f, sizeof(TFilme), 1, arqFilmes); // Atualiza ponteiro do anterior

    return true;
}

// BUSCA FILME - Procura filme na tabela hash usando encadeamento
bool buscaFilme(FILE *arqFilmes, FILE *tabHash, int codigo, TFilme *out) {
    // PASSO 1: CÁLCULO DO ÍNDICE - Determina posição na tabela hash
    int idx = hash(codigo); // Calcula índice usando função hash
    estHash slot;

    // PASSO 2: LEITURA DO SLOT - Lê slot da tabela hash
    fseek(tabHash, idx * sizeof(estHash), SEEK_SET);
    fread(&slot, sizeof(estHash), 1, tabHash);

    // PASSO 3: VERIFICAÇÃO DE VAZIO - Se slot está vazio, filme não existe
    if (slot.posArq == EMPTY_POS)
        return false;

    // PASSO 4: NAVEGAÇÃO NA LISTA - Percorre lista encadeada procurando o filme
    int pos_atual = slot.posArq; // Posição do primeiro elemento
    while (pos_atual != -1) {
        // PASSO 5: LEITURA DO FILME - Lê filme na posição atual
        fseek(arqFilmes, pos_atual * sizeof(TFilme), SEEK_SET);
        fread(out, sizeof(TFilme), 1, arqFilmes);

        // PASSO 6: VERIFICAÇÃO DE MATCH - Se encontrou o filme procurado
        if (out->codigo == codigo && out->ocupado)
            return true; // Filme encontrado e está ocupado

        // PASSO 7: PRÓXIMO ELEMENTO - Vai para próximo na lista encadeada
        pos_atual = out->prox;
    }
    return false; // Filme não encontrado
}

// REMOVE FILME - Remove filme da tabela hash (marca como não ocupado)
bool removeFilme(FILE *arqFilmes, FILE *tabHash, int codigo) {
    // PASSO 1: CÁLCULO DO ÍNDICE - Determina posição na tabela hash
    int idx = hash(codigo); // Calcula índice usando função hash
    estHash slot;

    // PASSO 2: LEITURA DO SLOT - Lê slot da tabela hash
    fseek(tabHash, idx * sizeof(estHash), SEEK_SET);
    fread(&slot, sizeof(estHash), 1, tabHash);

    // PASSO 3: VERIFICAÇÃO DE VAZIO - Se slot está vazio, filme não existe
    if (slot.posArq == EMPTY_POS)
        return false;

    // PASSO 4: NAVEGAÇÃO NA LISTA - Percorre lista encadeada procurando o filme
    int pos_anterior = -1; // Posição do elemento anterior
    int pos_atual = slot.posArq; // Posição do elemento atual
    TFilme atual_f, anterior_f;

    while (pos_atual != -1) {
        // PASSO 5: LEITURA DO FILME - Lê filme na posição atual
        fseek(arqFilmes, pos_atual * sizeof(TFilme), SEEK_SET);
        fread(&atual_f, sizeof(TFilme), 1, arqFilmes);

        // PASSO 6: VERIFICAÇÃO DE MATCH - Se encontrou o filme para remover
        if (atual_f.codigo == codigo && atual_f.ocupado) {
            // PASSO 7: MARCAÇÃO COMO REMOVIDO - Marca como não ocupado (remoção lógica)
            atual_f.ocupado = false;
            fseek(arqFilmes, pos_atual * sizeof(TFilme), SEEK_SET);
            fwrite(&atual_f, sizeof(TFilme), 1, arqFilmes);

            // PASSO 8: ATUALIZAÇÃO DO ENCADEAMENTO - Remove da lista encadeada
            if (pos_anterior == -1) { // Se é o primeiro elemento
                if (atual_f.prox == -1) { // Se é o único elemento
                    slot.posArq = EMPTY_POS; // Slot fica vazio
                    slot.codigo = EMPTY_POS; // Remove código
                } else { // Se tem próximo elemento
                    slot.posArq = atual_f.prox; // Próximo vira primeiro
                }
                fseek(tabHash, idx * sizeof(estHash), SEEK_SET);
                fwrite(&slot, sizeof(estHash), 1, tabHash); // Atualiza slot
            } else { // Se não é o primeiro elemento
                // PASSO 9: ATUALIZA PONTEIRO ANTERIOR - Anterior aponta para próximo
                fseek(arqFilmes, pos_anterior * sizeof(TFilme), SEEK_SET);
                fread(&anterior_f, sizeof(TFilme), 1, arqFilmes);
                anterior_f.prox = atual_f.prox; // Pula elemento removido
                fseek(arqFilmes, pos_anterior * sizeof(TFilme), SEEK_SET);
                fwrite(&anterior_f, sizeof(TFilme), 1, arqFilmes); // Atualiza anterior
            }
            return true; // Remoção bem-sucedida
        }
        // PASSO 10: PRÓXIMO ELEMENTO - Vai para próximo na lista
        pos_anterior = pos_atual;
        pos_atual = atual_f.prox;
    }
    return false; // Filme não encontrado
}

// IMPRIME TABELA HASH - Mostra slots ocupados da tabela hash
void printaTabela(FILE *tabHash) {
    estHash slot;
    rewind(tabHash); // Volta para início do arquivo
    
    // PASSO 1: CABEÇALHO - Mostra título da tabela
    printf("-------------------\n");
    printf("| Indice | Posicao|\n");
    printf("-------------------\n");
    
    int ocupadas = 0; // Contador de posições ocupadas
    
    // PASSO 2: LEITURA DOS SLOTS - Percorre todos os slots da tabela
    for (int i = 0; i < TABLE_SIZE; i++) {
        // PASSO 3: LEITURA DO SLOT - Lê slot da tabela hash
        if (fread(&slot, sizeof(estHash), 1, tabHash) != 1) {
            perror("Erro ao ler slot da tabela hash");
            return;
        }
        
        // PASSO 4: VERIFICAÇÃO DE OCUPAÇÃO - Se slot tem elementos
        if (slot.posArq != -1) {
            printf("| %-6d | %-6d |\n", i, slot.posArq); // Mostra índice e posição
            ocupadas++; // Incrementa contador
        }
    }
    
    // PASSO 5: RODAPÉ - Mostra estatísticas da tabela
    printf("-------------------\n");
    printf("Total de posicoes ocupadas: %d\n", ocupadas);
}
