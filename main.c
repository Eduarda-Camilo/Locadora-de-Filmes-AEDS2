#include <stdio.h>
#include <stdlib.h>
#include "funcionarios.h"
#include "filmes.h"
#include "locacoes.h"
#include "hash.h"

void menuPrincipal();
void menuFuncionarios();
void menuLocacoes();

int main() {
    menuPrincipal();
    return 0;
}

void menuPrincipal() {
    int opcao;
    do {
        // Limpa a tela
        // system("cls");
        
        // Borda superior
        printf("+================================================================================+\n");
        printf("|                          SISTEMA DE GESTAO DE FILMES                           |\n");
        printf("+================================================================================+\n");
        printf("|                                                                                |\n");
        printf("|  --- PARTE 1: ESTRUTURAS E OPERACOES BASICAS ---                              |\n");
        printf("|                                                                                |\n");
        printf("|  FUNCIONARIOS:                                                                 |\n");
        printf("|  1. Adicionar Funcionario                                                      |\n");
        printf("|  2. Remover Funcionario                                                        |\n");
        printf("|  3. Listar Funcionarios                                                        |\n");
        printf("|  4. Ordenar Funcionarios por Codigo (Bubble Sort)                             |\n");
        printf("|  5. Gerar Funcionarios Aleatorios (Base Desordenada)                          |\n");
        printf("|                                                                                |\n");
        printf("|  FILMES:                                                                       |\n");
        printf("|  6. Adicionar Filme                                                            |\n");
        printf("|  7. Remover Filme                                                              |\n");
        printf("|  8. Listar Filmes                                                              |\n");
        printf("|  9. Ordenar Filmes por Codigo (Bubble Sort)                                   |\n");
        printf("|  10. Gerar Filmes Aleatorios (Base Desordenada)                               |\n");
        printf("|                                                                                |\n");
        printf("|  LOCACOES:                                                                     |\n");
        printf("|  11. Criar Locacao                                                             |\n");
        printf("|  12. Finalizar Locacao                                                         |\n");
        printf("|  13. Listar Todas as Locacoes                                                  |\n");
        printf("|  14. Locacoes por Funcionario                                                  |\n");
        printf("|  15. Locacoes por Filme                                                        |\n");
        printf("|  16. Ordenar Locacoes por Data (Bubble Sort)                                  |\n");
        printf("|  17. Ordenar Locacoes por Codigo Funcionario e Filme (Bubble Sort)            |\n");
        printf("|  18. Gerar Locacoes Aleatorias (Base Desordenada)                             |\n");
        printf("|                                                                                |\n");
        printf("|  --- PARTE 2: ORDENACAO EXTERNA (FILMES) ---                                  |\n");
        printf("|                                                                                |\n");
        printf("|  19. Gerar Particoes Ordenadas (Selecao por Substituicao)                     |\n");
        printf("|  20. Imprimir Particoes Geradas                                                |\n");
        printf("|  21. Intercalar Particoes (Arvore de Vencedores)                              |\n");
        printf("|  22. Listar Filmes Ordenados (arquivo final)                                  |\n");
        printf("|  23. Ordenar Filmes por Selecao por Substituicao                              |\n");
        printf("|                                                                                |\n");
        printf("|  --- PARTE 3: TABELAS HASH (FILMES) ---                                       |\n");
        printf("|                                                                                |\n");
        printf("|  24. Inicializar Tabela Hash                                                   |\n");
        printf("|  25. Buscar Filme por Codigo (Hash)                                            |\n");
        printf("|  26. Inserir Filme no Hash                                                     |\n");
        printf("|  27. Remover Filme do Hash                                                     |\n");
        printf("|  28. Imprimir Tabela Hash                                                      |\n");
        printf("|                                                                                |\n");
        printf("|  0. Sair                                                                       |\n");
        printf("|                                                                                |\n");
        printf("+================================================================================+\n");
        printf("| Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();
        
        switch(opcao) {
            // Funcionarios
            case 1: adicionarFuncionario(); break;
            case 2: removerFuncionario(); break;
            case 3: listarFuncionarios(); break;
            case 4: ordenarFuncionariosPorCodigo(); break;
            case 5: {
                int qtd;
                printf("Quantos funcionarios deseja gerar? "); //Quantidade para gerar base desordenada de funcionarios
                scanf("%d", &qtd); // O sistema captura o valor dado pelo usuario
                getchar();
                gerarFuncionariosAleatorios(qtd); // Chama a funcao para gerar funcionarios aleatorios
                break;
            }
            // Filmes
            case 6: adicionarFilme(); break;
            case 7: removerFilme(); break;
            case 8: listarFilmes(); break;
            case 9: ordenarFilmesPorCodigo(); break;
            case 10: {
                int qtd;
                printf("Quantos filmes deseja gerar? "); //Quantidade para gerar base desordenada de filmes
                scanf("%d", &qtd); // O sistema captura o valor dado pelo usuario
                getchar();
                gerarFilmesAleatorios(qtd); // Chama a funcao para gerar filmes aleatorios
                break;
            }
            // Locacoes
            case 11: criarLocacao(); break;
            case 12: finalizarLocacao(); break;
            case 13: listarLocacoes(); break;
            case 14: listarLocacoesPorFuncionario(); break;
            case 15: listarLocacoesPorFilme(); break;
            case 16: ordenarLocacoesPorData(); break;
            case 17: ordenarLocacoesPorCodigoFuncionarioFilme(); break;
            case 18: {
                int qtd;
                printf("Quantas locacoes deseja gerar? "); //Quantidade para gerar base desordenada de locacoes
                scanf("%d", &qtd); // O sistema captura o valor dado pelo usuario
                getchar();
                gerarLocacoesAleatorias(qtd); // Chama a funcao para gerar locacoes aleatorias
                break;
            }
            // Ordenacao Externa (Filmes)
            case 19: {
                FILE *arq = fopen("filmes.dat", "rb");
                if (!arq) { printf("Erro ao abrir filmes.dat\n"); break; }
                int qtd_particoes = selecao_por_substituicao_filmes(arq, 5);
                fclose(arq);
                printf("%d particoes geradas com sucesso!\n", qtd_particoes);
                break;
            }
            case 20: {
                int qtd;
                printf("Quantas particoes deseja imprimir? ");
                scanf("%d", &qtd);
                getchar();
                imprime_particoes_filmes(qtd);
                break;
            }
            case 21: {
                int qtd;
                printf("Quantas particoes deseja intercalar? ");
                scanf("%d", &qtd);
                getchar();
                intercalacao_arvore_vencedores(qtd, "filmes_ordenado.dat");
                break;
            }
            case 22: {
                FILE *file = fopen("filmes_ordenado.dat", "rb");
                if (!file) { printf("Arquivo filmes_ordenado.dat nao encontrado.\n"); break; }
                Filme *filme;
                printf("\n==== Filmes Ordenados ====\n");
                while ((filme = le_filme(file)) != NULL) {
                    imprime_filme(filme);
                    free(filme);
                }
                fclose(file);
                break;
            }
            case 23: ordenarFilmesPorSelecaoSubstituicao(); break;
            // Tabelas Hash (Filmes)
            case 24: {
                FILE *tabHash = fopen("hash_filmes.dat", "wb+");
                if (!tabHash) { printf("Erro ao criar tabela hash!\n"); break; }
                initTabela(tabHash);
                fclose(tabHash);
                FILE *listas = fopen("hash_listas.dat", "wb");
                if (listas) fclose(listas);
                printf("Tabela hash inicializada.\n");
                break;
            }
            case 25: {
                int codigo;
                printf("Digite o codigo para buscar: ");
                scanf("%d", &codigo);
                getchar();
                FILE *arq = fopen("hash_listas.dat", "rb");
                FILE *tabHash = fopen("hash_filmes.dat", "rb");
                if (!arq || !tabHash) { if (arq) fclose(arq); if (tabHash) fclose(tabHash); printf("Arquivos nao encontrados!\n"); break; }
                TFilme v;
                if (buscaFilme(arq, tabHash, codigo, &v)) {
                                         printf("Filme encontrado: %d | %s | %s | %d | %s | %d\n",
                           v.codigo, v.titulo, v.diretor, v.ano, v.genero, v.codigo_funcionario);
                } else {
                    printf("Filme nao encontrado na hash.\n");
                }
                fclose(arq);
                fclose(tabHash);
                break;
            }
            case 26: {
                int codigo;
                printf("Digite o codigo do filme para inserir no hash: ");
                scanf("%d", &codigo);
                getchar();
                FILE *arq = fopen("hash_listas.dat", "rb+");
                FILE *tabHash = fopen("hash_filmes.dat", "rb+");
                if (!arq || !tabHash) { if (arq) fclose(arq); if (tabHash) fclose(tabHash); printf("Arquivos nao encontrados!\n"); break; }
                TFilme vhash;
                if (buscaFilme(arq, tabHash, codigo, &vhash)) {
                    printf("Filme ja existe na hash.\n");
                    fclose(arq);
                    fclose(tabHash);
                    break;
                }
                int idxV = buscaSequencialFilme(codigo);
                if (idxV == -1) {
                    printf("Codigo nao encontrado em filmes.dat.\n");
                    fclose(arq);
                    fclose(tabHash);
                    break;
                }
                Filme vfile;
                if (buscarFilmePorIndice(idxV, &vfile) != 0) {
                    printf("Falha ao ler filme.\n");
                    fclose(arq);
                    fclose(tabHash);
                    break;
                }
                TFilme v;
                v.codigo = vfile.codigo;
                strcpy(v.titulo, vfile.titulo);
                strcpy(v.diretor, vfile.diretor);
                v.ano = vfile.ano;
                strcpy(v.genero, vfile.genero);
                v.codigo_funcionario = vfile.codigo_funcionario;
                v.prox = -1;
                v.ocupado = true;
                if (insereFilme(arq, tabHash, &v)) printf("Filme inserido no hash com sucesso!\n");
                else printf("Erro ao inserir filme no hash.\n");
                fclose(arq);
                fclose(tabHash);
                break;
            }
            case 27: {
                int codigo;
                printf("Digite o codigo do filme para remover do hash: ");
                scanf("%d", &codigo);
                getchar();
                FILE *arq = fopen("hash_listas.dat", "rb+");
                FILE *tabHash = fopen("hash_filmes.dat", "rb+");
                if (!arq || !tabHash) { if (arq) fclose(arq); if (tabHash) fclose(tabHash); printf("Arquivos nao encontrados!\n"); break; }
                if (removeFilme(arq, tabHash, codigo)) printf("Filme removido da hash com sucesso!\n");
                else printf("Filme nao encontrado na hash.\n");
                fclose(arq);
                fclose(tabHash);
                break;
            }
            case 28: {
                FILE *tabHash = fopen("hash_filmes.dat", "rb");
                if (!tabHash) { printf("Tabela hash nao encontrada!\n"); break; }
                printaTabela(tabHash);
                fclose(tabHash);
                break;
            }
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 0);
}

void menuFuncionarios() {
    int opcao;
    do {
        printf("\n--- Menu Funcionarios ---");
        printf("\n1. Adicionar Funcionario");
        printf("\n2. Remover Funcionario");
        printf("\n3. Listar Funcionarios");
        printf("\n4. Ordenar Funcionarios por Codigo");
        printf("\n5. Gerar Funcionarios Aleatorios");
        printf("\n0. Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();
        switch(opcao) {
            case 1: adicionarFuncionario(); break;
            case 2: removerFuncionario(); break;
            case 3: listarFuncionarios(); break;
            case 4: ordenarFuncionariosPorCodigo(); break;
            case 5: {
                int qtd;
                printf("Quantos funcionarios deseja gerar? ");
                scanf("%d", &qtd);
                getchar();
                gerarFuncionariosAleatorios(qtd);
                break;
            }
            case 0: break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);
}


void menuLocacoes() {
    int opcao;
    do {
        printf("\n--- Menu Locacoes ---");
        printf("\n1. Criar Locacao");
        printf("\n2. Finalizar Locacao");
        printf("\n3. Listar Todas as Locacoes");
        printf("\n4. Locacoes por Funcionario");
        printf("\n5. Locacoes por Filme");
        printf("\n6. Ordenar Locacoes por Data");
        printf("\n7. Ordenar Locacoes por Codigo Funcionario e Filme");
        printf("\n8. Gerar Locacoes Aleatorias");
        printf("\n0. Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();
        switch(opcao) {
            case 1: criarLocacao(); break;
            case 2: finalizarLocacao(); break;
            case 3: listarLocacoes(); break;
            case 4: listarLocacoesPorFuncionario(); break;
            case 5: listarLocacoesPorFilme(); break;
            case 6: ordenarLocacoesPorData(); break;
            case 7: ordenarLocacoesPorCodigoFuncionarioFilme(); break;
            case 8: {
                int qtd;
                printf("Quantas locacoes deseja gerar? "); //Quantidade para gerar base desordenada de locacoes
                scanf("%d", &qtd); // O sistema captura o valor dado pelo usuario
                getchar();
                gerarLocacoesAleatorias(qtd); // Chama a funcao para gerar locacoes aleatorias
                break;
            }
            case 0: break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);
}
