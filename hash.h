#ifndef HASH_H
#define HASH_H
#include <stdio.h>
#include <stdbool.h>

#define TABLE_SIZE 10007
#define EMPTY_POS -1

typedef struct {
    int codigo;
    int posArq;
    int prox;
} estHash;

typedef struct {
    int codigo;
    char titulo[50];
    char diretor[50];
    int ano;
    char genero[20];
    int codigo_funcionario;
    int prox;
    bool ocupado;
} TFilme;

int hash(int codigo);
void initTabela(FILE *tabHash);
bool insereFilme(FILE *arqFilmes, FILE *tabHash, TFilme *f);
bool buscaFilme(FILE *arqFilmes, FILE *tabHash, int codigo, TFilme *out);
bool removeFilme(FILE *arqFilmes, FILE *tabHash, int codigo);
void printaTabela(FILE *tabHash);

#endif
