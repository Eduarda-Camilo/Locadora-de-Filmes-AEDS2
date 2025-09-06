#ifndef FUNCIONARIOS_H
#define FUNCIONARIOS_H

typedef struct {
    int codigo;
    char nome[100];
    int idade;
} Funcionario;

void adicionarFuncionario();
void removerFuncionario();
void listarFuncionarios();
int buscaSequencialFuncionario(int codigo);
int buscaBinariaFuncionario(int codigo);
void ordenarFuncionariosPorCodigo();
void gerarFuncionariosAleatorios(int quantidade); //Gera base desordenada de funcionarios
int contarFuncionarios();
int buscarFuncionarioPorIndice(int indice, Funcionario *f);

#endif // FUNCIONARIOS_H
