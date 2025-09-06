#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "filmes.h"
#include "funcionarios.h"
#include "hash.h"

int carregarTotalFilmes() {
    FILE *file = fopen("filmes.dat", "rb");
    if (!file) return 0;
    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    fclose(file);
    return (int)(tamanho / (long)sizeof(Filme));
}

int buscaSequencialFilme(int codigo) { //percorre como se fosse uma lista um a um
    FILE *file = fopen("filmes.dat", "rb");
    if (!file) return -1;
    Filme f;
    int idx = 0;
    while (fread(&f, sizeof(Filme), 1, file)) {
        if (f.codigo == codigo) {
            fclose(file);
            return idx;
        }
        idx++;
    }
    fclose(file);
    return -1;
}

int buscaBinariaFilme(int codigo) { //divide o arquivo pela metade e busca o codigo
    FILE *file = fopen("filmes.dat", "rb");
    if (!file) return -1;
    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    int total = (int)(tamanho / (long)sizeof(Filme));
    int inicio = 0, fim = total - 1;
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        Filme f;
        fseek(file, meio * (long)sizeof(Filme), SEEK_SET);
        fread(&f, sizeof(Filme), 1, file);
        if (codigo == f.codigo) {
            fclose(file);
            return meio;
        }
        if (codigo < f.codigo) fim = meio - 1; else inicio = meio + 1;
    }
    fclose(file);
    return -1;
}

int buscarFilmePorIndice(int indice, Filme *f) {
    FILE *file = fopen("filmes.dat", "rb");
    if (!file) return -1;
    fseek(file, indice * (long)sizeof(Filme), SEEK_SET);
    if (fread(f, sizeof(Filme), 1, file) != 1) {
        fclose(file);
        return -1;
    }
    fclose(file);
    return 0;
}

void adicionarFilme() {
    Filme novo;
    printf("\n--- Cadastro de Filme ---\n");
    printf("Codigo: ");
    scanf("%d", &novo.codigo);
    getchar();
    if (buscaSequencialFilme(novo.codigo) != -1) {
        printf("Ja existe um filme com esse codigo!\n");
        return;
    }
    printf("Titulo: ");
    fgets(novo.titulo, sizeof(novo.titulo), stdin);
    novo.titulo[strcspn(novo.titulo, "\n")] = '\0';
    printf("Diretor: ");
    fgets(novo.diretor, sizeof(novo.diretor), stdin);
    novo.diretor[strcspn(novo.diretor, "\n")] = '\0';
    printf("Ano: ");
    scanf("%d", &novo.ano);
    getchar();
    printf("Genero: ");
    fgets(novo.genero, sizeof(novo.genero), stdin);
    novo.genero[strcspn(novo.genero, "\n")] = '\0';
    printf("Codigo do funcionario responsavel: ");
    scanf("%d", &novo.codigo_funcionario);
    getchar();
    if (buscaBinariaFuncionario(novo.codigo_funcionario) == -1) {
        printf("Funcionario com esse codigo nao encontrado!\n");
        return;
    }
    FILE *file = fopen("filmes.dat", "ab");
    if (!file) {
        printf("Erro ao salvar filme!\n");
        return;
    }
    fwrite(&novo, sizeof(Filme), 1, file);
    fclose(file);
    printf("Filme salvo com sucesso!\n");
}

void listarFilmes() { //lista todos os filmes
    printf("\n--- Lista de Filmes ---\n");
    FILE *file = fopen("filmes.dat", "rb");
    if (!file) {
        printf("Nenhum filme cadastrado.\n");
        return;
    }
    Filme f;
    int i = 1;
    while (fread(&f, sizeof(Filme), 1, file)) {
        printf("%d) Codigo: %d | Titulo: %s | Diretor: %s | Ano: %d | Genero: %s | Codigo Resp.: %d\n",
               i++, f.codigo, f.titulo, f.diretor, f.ano, f.genero, f.codigo_funcionario);
    }
    fclose(file);
}

void buscarFilmePorCodigo() {
    int codigo;
    printf("\n--- Busca por Codigo ---\n");
    printf("Qual codigo voce quer? ");
    scanf("%d", &codigo);
    getchar();
    FILE *file = fopen("filmes.dat", "rb");
    if (!file) {
        printf("Arquivo de filmes nao encontrado!\n");
        return;
    }
    Filme f;
    int encontrado = 0;
    while (fread(&f, sizeof(Filme), 1, file)) {
        if (f.codigo == codigo) {
            printf("Codigo: %d\nTitulo: %s\nDiretor: %s\nAno: %d\nGenero: %s\nCodigo do responsavel: %d\n",
                   f.codigo, f.titulo, f.diretor, f.ano, f.genero, f.codigo_funcionario);
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) printf("Codigo %d nao foi encontrado!\n", codigo);
    fclose(file);
}

void removerFilme() {
    int codigo;
    printf("\n--- Remover Filme ---\n");
    printf("Digite o codigo que quer remover: ");
    scanf("%d", &codigo);
    getchar();
    FILE *original = fopen("filmes.dat", "rb");
    FILE *temp = fopen("temp_filmes.dat", "wb");
    if (!original || !temp) {
        printf("Erro abrindo os arquivos!");
        if (original) fclose(original);
        if (temp) fclose(temp);
        return;
    }
    Filme f;
    int removido = 0;
    while (fread(&f, sizeof(Filme), 1, original)) {
        if (f.codigo == codigo) {
            removido = 1;
            continue;
        }
        fwrite(&f, sizeof(Filme), 1, temp);
    }
    fclose(original);
    fclose(temp);
    if (removido) {
        remove("filmes.dat");
        rename("temp_filmes.dat", "filmes.dat");
        printf("Filme removido com sucesso!\n");
    } else {
        remove("temp_filmes.dat");
        printf("Codigo %d nao encontrado!\n", codigo);
    }
}

// BUBBLE SORT - Ordena filmes por código em memória secundária
void ordenarFilmesPorCodigo() {
    // PASSO 1: PREPARAÇÃO - Abre arquivo e calcula quantidade de filmes
    FILE *file = fopen("filmes.dat", "rb"); // Abre arquivo para leitura
    if (!file) {
        printf("Arquivo de filmes nao encontrado!\n");
        return;
    }
    fseek(file, 0, SEEK_END); // Vai para o final do arquivo
    long tamanho = ftell(file); // Pega o tamanho total do arquivo
    int total = (int)(tamanho / (long)sizeof(Filme)); // Calcula quantos filmes existem
    fclose(file); // Fecha o arquivo
    
    // Verifica se há filmes para ordenar
    if (total == 0) {
        printf("Nenhum filme para ordenar.\n");
        return;
    }
    
    // PASSO 2: ABRE ARQUIVO PARA EDIÇÃO - Modo rb+ permite leitura e escrita
    FILE *original = fopen("filmes.dat", "rb+");
    if (!original) {
        printf("Erro ao abrir arquivo para ordenacao\n");
        return;
    }
    
    // Variáveis para o algoritmo Bubble Sort
    Filme f1, f2; // Dois filmes para comparação
    int trocou; // Flag para controlar se houve troca na iteração
    
    // PASSO 3: LOOP PRINCIPAL - Repete enquanto houver trocas
    do {
        trocou = 0; // Inicializa flag de troca
        rewind(original); // Volta para o início do arquivo
        
        // PASSO 4: COMPARAÇÃO DE PARES - Percorre todos os pares adjacentes
        for (int i = 0; i < total - 1; i++) {
            // Posiciona no par atual (posição i e i+1)
            fseek(original, i * (long)sizeof(Filme), SEEK_SET);
            
            // Lê dois filmes consecutivos
            fread(&f1, sizeof(Filme), 1, original); // Filme na posição i
            fread(&f2, sizeof(Filme), 1, original); // Filme na posição i+1
            
            // PASSO 5: COMPARAÇÃO E TROCA - Se f1 > f2, troca de posição
            if (f1.codigo > f2.codigo) {
                // Volta para a posição i para fazer a troca
                fseek(original, i * (long)sizeof(Filme), SEEK_SET);
                
                // Escreve f2 na posição de f1 (f2 vai para posição i)
                fwrite(&f2, sizeof(Filme), 1, original);
                
                // Escreve f1 na posição de f2 (f1 vai para posição i+1)
                fwrite(&f1, sizeof(Filme), 1, original);
                
                trocou = 1; // Marca que houve troca nesta iteração
            }
        }
    } while (trocou); // Repete enquanto houver trocas
    
    // PASSO 6: FINALIZAÇÃO - Fecha arquivo e confirma ordenação
    fclose(original);
    printf("Filmes ordenados por codigo!\n");
}

// ORDENAÇÃO EXTERNA COMPLETA - Combina Seleção por Substituição + Árvore de Vencedores
void ordenarFilmesPorSelecaoSubstituicao() {
    // PASSO 1: PREPARAÇÃO - Abre arquivo original de filmes
    FILE *arq = fopen("filmes.dat", "rb"); // Abre arquivo para leitura
    if (!arq) {
        printf("Arquivo de filmes nao encontrado!\n");
        return;
    }
    
    // PASSO 2: INICIALIZAÇÃO DO LOG - Cria arquivo de log para acompanhar processo
    FILE *log = fopen("log_ordenacao.txt", "a"); // Abre log em modo append
    if (log) fprintf(log, "Iniciando ordenacao por selecao por substituicao...\n");
    
    // PASSO 3: CONFIGURAÇÃO DA MEMÓRIA - Define tamanho limitado da memória
    int mem_size = 5; // Simula memória limitada (5 filmes por vez)
    
    // PASSO 4: SELEÇÃO POR SUBSTITUIÇÃO - Cria partições ordenadas
    // Esta função lê o arquivo em pedaços e cria partições ordenadas
    int qtd_particoes = selecao_por_substituicao_filmes(arq, mem_size);
    fclose(arq); // Fecha arquivo original
    
    printf("%d particoes geradas com sucesso!\n", qtd_particoes);
    if (log) {
        fprintf(log, "%d particoes geradas com sucesso.\n", qtd_particoes);
        fprintf(log, "Iniciando intercalacao otima (arvore de vencedores)...\n");
    }
    
    // PASSO 5: ÁRVORE DE VENCEDORES - Intercala partições em arquivo final
    // Esta função pega todas as partições e as intercala de forma otimizada
    intercalacao_arvore_vencedores(qtd_particoes, "filmes_ordenado.dat");
    printf("Arquivo filmes_ordenado.dat gerado com sucesso!\n");
    if (log) fprintf(log, "Arquivo filmes_ordenado.dat gerado com sucesso.\n");
    
    // PASSO 6: SUBSTITUIÇÃO DO ARQUIVO - Substitui arquivo original pelo ordenado
    if (remove("filmes.dat") == 0) { // Remove arquivo original
        if (rename("filmes_ordenado.dat", "filmes.dat") == 0) { // Renomeia ordenado
            printf("Arquivo filmes.dat foi substituido pelo arquivo ordenado com sucesso!\n");
            if (log) fprintf(log, "Arquivo filmes.dat foi substituido.\n");
        } else {
            printf("Erro ao renomear filmes_ordenado.dat para filmes.dat\n");
            if (log) fprintf(log, "Erro ao renomear.\n");
        }
    } else {
        printf("Erro ao remover filmes.dat original. O arquivo ordenado foi salvo como filmes_ordenado.dat\n");
        if (log) fprintf(log, "Erro ao remover original.\n");
    }
    
    // PASSO 7: FINALIZAÇÃO DO LOG - Fecha arquivo de log
    if (log) {
        fprintf(log, "---\n"); // Separador entre execuções
        fclose(log);
    }
}

// GERA FILMES ALEATÓRIOS - Cria base desordenada para testes
void gerarFilmesAleatorios(int quantidade) {
    if (quantidade <= 0) return;
    
    // Abre arquivo para adicionar filmes (modo append)
    FILE *file = fopen("filmes.dat", "ab");
    if (!file) {
        printf("Erro ao abrir arquivo para gravar filmes aleatorios\n");
        return;
    }
    
    // Inicializa gerador de números aleatórios
    srand((unsigned)time(NULL));
    
    // Arrays com dados predefinidos para gerar filmes realistas
    const char *titulos[] = {"O Poderoso Chefao","Titanic","Avatar","Vingadores","Star Wars","Jurassic Park","Forrest Gump","Matrix","Pulp Fiction"};
    const char *diretores[]  = {"Francis Ford Coppola","James Cameron","Christopher Nolan","Steven Spielberg","Quentin Tarantino","Martin Scorsese","Ridley Scott"};
    const char *generos[]   = {"Drama","Acao","Comedia","Romance","Ficcao","Terror","Suspense","Aventura"};
    
    // Calcula tamanho dos arrays
    int numTitulos = (int)(sizeof(titulos)/sizeof(titulos[0]));
    int numDiretores  = (int)(sizeof(diretores)/sizeof(diretores[0]));
    int numGeneros   = (int)(sizeof(generos)/sizeof(generos[0]));
    
    // Verifica se existem funcionários para associar aos filmes
    int totalFuncionarios = contarFuncionarios();
    if (totalFuncionarios == 0) {
        printf("Nenhum funcionario cadastrado para associar filme.\n");
        fclose(file);
        return;
    }
    
    // Loop para gerar a quantidade solicitada de filmes
    for (int i = 0; i < quantidade; ) {
        Filme f;
        int valido;
        
        // Gera código único para o filme
        do {
            valido = 1;
            f.codigo = 1 + rand() % 999999; // Códigos entre 1 e 999999
            // Verifica se código já existe (busca sequencial)
            if (buscaSequencialFilme(f.codigo) != -1) valido = 0;
        } while (!valido);
        
        // Preenche dados do filme aleatoriamente
        strcpy(f.titulo, titulos[rand() % numTitulos]);
        strcpy(f.diretor,  diretores[rand() % numDiretores]);
        f.ano = 2000 + rand() % 23; // Anos entre 2000 e 2022
        strcpy(f.genero, generos[rand() % numGeneros]);
        
        // Associa filme a um funcionário aleatório
        int idxFunc = rand() % totalFuncionarios;
        Funcionario func;
        if (buscarFuncionarioPorIndice(idxFunc, &func) == -1) {
            printf("Erro ao carregar funcionario para filme aleatorio.\n");
            fclose(file);
            return;
        }
        f.codigo_funcionario = func.codigo;
        
        // Salva filme no arquivo
        fwrite(&f, sizeof(Filme), 1, file);
        i++;
    }
    
    fclose(file);
    printf("%d filmes aleatorios gerados com sucesso!\n", quantidade);
}

int contarFilmes() {
    FILE *file = fopen("filmes.dat", "rb");
    if (!file) return 0;
    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    fclose(file);
    return (int)(tamanho / (long)sizeof(Filme));
}

int gerarParticoesFilmes() {
    FILE *entrada = fopen("filmes.dat", "rb");
    if (!entrada) {
        printf("Erro ao abrir filmes.dat\n");
        return 0;
    }
    fclose(entrada);
    return 1;
}

/* ===== menus para a hash ===== */

void menu_buscar_hash() {
    int codigo;
    printf("\n--- Buscar Filme (Hash - Encadeamento Exterior) ---\n");
    printf("Codigo: ");
    scanf("%d", &codigo);
    getchar();
    Filme f;
    if (hash_buscar(codigo, &f)) {
        printf("Encontrado: %d | %s | %s | %d | %s | %d\n",
                               f.codigo, f.titulo, f.diretor, f.ano, f.genero, f.codigo_funcionario);
    } else {
        printf("Nao encontrado na hash.\n");
    }
}

void menu_inserir_hash() {
    int codigo;
    printf("\n--- Inserir no Indice Hash (a partir de filmes.dat) ---\n");
    printf("Codigo existente em filmes.dat: ");
    scanf("%d", &codigo);
    getchar();
    int idx = buscaSequencialFilme(codigo);
    if (idx == -1) {
        printf("Codigo nao existe em filmes.dat.\n");
        return;
    }
    Filme f;
    if (buscarFilmePorIndice(idx, &f) != 0) {
        printf("Falha ao ler filme.\n");
        return;
    }
    if (hash_inserir(&f)) printf("Inserido no indice hash.\n");
    else printf("Ja existe no indice hash.\n");
}

void menu_remover_hash() {
    int codigo;
    printf("\n--- Remover do Indice Hash ---\n");
    printf("Codigo: ");
    scanf("%d", &codigo);
    getchar();
    if (hash_remover(codigo)) printf("Removido do indice hash.\n");
    else printf("Nao encontrado no indice hash.\n");
}

/* opcional: gerar direto na hash, para testes de carga */
void gerarFilmesHashAleatorios(int quantidade) {
    if (quantidade <= 0) return;
    srand((unsigned)time(NULL));
    const char *titulos[] = {"O Poderoso Chefao","Titanic","Avatar","Vingadores","Star Wars","Jurassic Park","Forrest Gump","Matrix","Pulp Fiction"};
    const char *diretores[]  = {"Francis Ford Coppola","James Cameron","Christopher Nolan","Steven Spielberg","Quentin Tarantino","Martin Scorsese","Ridley Scott"};
    const char *generos[]   = {"Drama","Acao","Comedia","Romance","Ficcao","Terror","Suspense","Aventura"};
    int numTitulos = (int)(sizeof(titulos)/sizeof(titulos[0]));
    int numDiretores  = (int)(sizeof(diretores)/sizeof(diretores[0]));
    int numGeneros   = (int)(sizeof(generos)/sizeof(generos[0]));
    int totalFuncionarios = contarFuncionarios();
    if (totalFuncionarios == 0) return;
    for (int i = 0; i < quantidade; ) {
        Filme f;
        f.codigo = 1 + rand() % 999999; // Codigos entre 1 e 999999
        strcpy(f.titulo, titulos[rand() % numTitulos]);
        strcpy(f.diretor,  diretores[rand() % numDiretores]);
        f.ano = 2000 + rand() % 23;
        strcpy(f.genero, generos[rand() % numGeneros]);
        Funcionario func;
        if (buscarFuncionarioPorIndice(rand() % contarFuncionarios(), &func) != 0) continue;
        f.codigo_funcionario = func.codigo;
        if (hash_inserir(&f)) i++;
    }
}

// Implementacao das funcoes de hash para filmes usando o sistema oficial
int hash_buscar(int codigo, Filme *f) {
    // Abre os arquivos do sistema de hash oficial
    FILE *arq = fopen("hash_listas.dat", "rb");
    FILE *tabHash = fopen("hash_filmes.dat", "rb");
    if (!arq || !tabHash) {
        if (arq) fclose(arq);
        if (tabHash) fclose(tabHash);
        return 0;
    }
    
    // Usa a funcao oficial de busca
    TFilme tf;
    bool encontrou = buscaFilme(arq, tabHash, codigo, &tf);
    
    if (encontrou) {
        // Converte TFilme para Filme
        f->codigo = tf.codigo;
        strcpy(f->titulo, tf.titulo);
        strcpy(f->diretor, tf.diretor);
        f->ano = tf.ano;
        strcpy(f->genero, tf.genero);
        f->codigo_funcionario = tf.codigo_funcionario;
    }
    
    fclose(arq);
    fclose(tabHash);
    
    return encontrou ? 1 : 0;
}

int hash_inserir(Filme *f) {
    if (!f) return 0;
    
    // Abre os arquivos do sistema de hash oficial
    FILE *arq = fopen("hash_listas.dat", "rb+");
    FILE *tabHash = fopen("hash_filmes.dat", "rb+");
    if (!arq || !tabHash) {
        if (arq) fclose(arq);
        if (tabHash) fclose(tabHash);
        return 0;
    }
    
    // Converte Filme para TFilme
    TFilme tf;
    tf.codigo = f->codigo;
    strcpy(tf.titulo, f->titulo);
    strcpy(tf.diretor, f->diretor);
    tf.ano = f->ano;
    strcpy(tf.genero, f->genero);
    tf.codigo_funcionario = f->codigo_funcionario;
    tf.prox = -1;
    tf.ocupado = true;
    
    // Usa a funcao oficial de insercao
    bool inserido = insereFilme(arq, tabHash, &tf);
    
    fclose(arq);
    fclose(tabHash);
    
    return inserido ? 1 : 0;
}

int hash_remover(int codigo) {
    // Abre os arquivos do sistema de hash oficial
    FILE *arq = fopen("hash_listas.dat", "rb+");
    FILE *tabHash = fopen("hash_filmes.dat", "rb+");
    if (!arq || !tabHash) {
        if (arq) fclose(arq);
        if (tabHash) fclose(tabHash);
        return 0;
    }
    
    // Usa a funcao oficial de remocao
    bool removido = removeFilme(arq, tabHash, codigo);
    
    fclose(arq);
    fclose(tabHash);
    
    return removido ? 1 : 0;
}
