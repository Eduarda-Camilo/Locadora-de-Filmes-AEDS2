#ifndef LOCACOES_H
#define LOCACOES_H

typedef struct {
    int codigo_funcionario;
    int codigo_filme;
    char data_inicio[11];
    char data_fim[11];
    char status[20];
} Locacao;

void criarLocacao();
void finalizarLocacao();
void listarLocacoes();
void listarLocacoesPorFuncionario();
void listarLocacoesPorFilme();
int buscaSequencialLocacao(int codigo_func, int codigo_filme);
int buscaBinariaLocacao(int codigo_func, int codigo_filme);
void ordenarLocacoesPorData();
void ordenarLocacoesPorCodigoFuncionarioFilme();
void gerarLocacoesAleatorias(int quantidade); //Gera base desordenada de locacoes
int contarLocacoes();

#endif // LOCACOES_H
