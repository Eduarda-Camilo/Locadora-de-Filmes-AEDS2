#ifndef FILMES_H
#define FILMES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int codigo;
    char titulo[50];
    char diretor[50];
    int  ano;
    char genero[20];
    int codigo_funcionario;
} Filme;

void adicionarFilme();
void removerFilme();
void listarFilmes();
void buscarFilmePorCodigo();
int  buscaSequencialFilme(int codigo);
int  buscaBinariaFilme(int codigo);
void ordenarFilmesPorCodigo();
void ordenarFilmesPorSelecaoSubstituicao();
void gerarFilmesAleatorios(int quantidade); //Gera base desordenada de filmes
int  contarFilmes();
int  buscarFilmePorIndice(int indice, Filme *f);
int  gerarParticoesFilmes();
void imprime_particoes_filmes(int qtd_particoes);
int  selecao_por_substituicao_filmes(FILE *arq, int mem_size);
void intercalacao_arvore_vencedores(int qtd_particoes, const char *saida_final);
Filme* le_filme(FILE *arq);
void imprime_filme(Filme *f);

// Funcoes de hash para filmes
int hash_buscar(int codigo, Filme *f);
int hash_inserir(Filme *f);
int hash_remover(int codigo);

#endif
