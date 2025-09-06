# GUIA COMPLETO - SISTEMA DE GESTÃO DE FILMES

## 📋 ESTRUTURA GERAL DO PROJETO

### **Arquivos Principais:**
- `main.c` - Menu principal e controle do sistema
- `funcionarios.c/h` - Gestão de funcionários
- `filmes.c/h` - Gestão de filmes
- `locacoes.c/h` - Gestão de locações
- `hash.c/h` - Sistema de tabelas hash
- `particiona_filmes.c` - Ordenação externa

---

## 🏗️ ESTRUTURAS DE DADOS

### **1. Funcionario (funcionarios.h)**
```c
typedef struct {
    int codigo;        // Código único do funcionário
    char nome[100];    // Nome completo
    int idade;         // Idade
} Funcionario;
```

### **2. Filme (filmes.h)**
```c
typedef struct {
    int codigo;                // Código único do filme
    char titulo[50];           // Título do filme
    char diretor[50];          // Nome do diretor
    int ano;                   // Ano de lançamento
    char genero[20];           // Gênero
    int codigo_funcionario;    // Funcionário responsável
} Filme;
```

### **3. Locacao (locacoes.h)**
```c
typedef struct {
    int codigo_funcionario;    // Código do funcionário
    int codigo_filme;          // Código do filme
    char data_inicio[11];      // Data de início (DD/MM/AAAA)
    char data_fim[11];         // Data de fim (DD/MM/AAAA)
    char status[20];           // ATIVA ou FINALIZADA
} Locacao;
```

### **4. Estruturas Hash (hash.h)**
```c
typedef struct {
    int codigo;    // Código do filme
    int posArq;    // Posição no arquivo
    int prox;      // Próximo na lista encadeada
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
```

---

## 📁 ARQUIVOS DE DADOS

### **Arquivos .dat:**
- `funcionarios.dat` - Base de funcionários
- `filmes.dat` - Base de filmes
- `locacoes.dat` - Base de locações
- `hash_filmes.dat` - Tabela hash de filmes
- `hash_listas.dat` - Listas encadeadas da hash
- `filmes_ordenado.dat` - Resultado da ordenação externa
- `particao_X.dat` - Partições da ordenação externa

---

## 🔍 ALGORITMOS DE BUSCA

### **1. Busca Sequencial**
- **Complexidade:** O(n)
- **Implementação:** Percorre arquivo sequencialmente
- **Uso:** Verificação de unicidade, busca simples

### **2. Busca Binária**
- **Complexidade:** O(log n)
- **Implementação:** Divide arquivo pela metade
- **Uso:** Busca eficiente em arquivos ordenados

---

## 🔄 ALGORITMOS DE ORDENAÇÃO

### **1. Bubble Sort (Interna)**
- **Complexidade:** O(n²)
- **Implementação:** Compara elementos adjacentes
- **Uso:** Ordenação básica de funcionários, filmes e locações

### **2. Seleção por Substituição (Externa)**
- **Complexidade:** O(n log m) onde m = tamanho da memória
- **Implementação:** Cria partições ordenadas
- **Uso:** Ordenação externa de filmes

### **3. Árvore de Vencedores (Externa)**
- **Complexidade:** O(n log k) onde k = número de partições
- **Implementação:** Merge otimizado de partições
- **Uso:** Intercalação de partições ordenadas

---

## 🗂️ SISTEMA DE HASH

### **Função Hash:**
```c
int hash(int codigo) {
    return codigo % TABLE_SIZE;  // TABLE_SIZE = 10007
}
```

### **Resolução de Colisões:**
- **Método:** Encadeamento externo
- **Implementação:** Listas encadeadas
- **Arquivos:** `hash_filmes.dat` + `hash_listas.dat`

### **Operações Hash:**
- **Inserir:** `insereFilme()`
- **Buscar:** `buscaFilme()`
- **Remover:** `removeFilme()`

---

## 📊 FLUXO DE DADOS

### **1. Geração de Dados:**
```
gerarFuncionariosAleatorios() → funcionarios.dat
gerarFilmesAleatorios() → filmes.dat
gerarLocacoesAleatorias() → locacoes.dat
```

### **2. Ordenação Externa:**
```
filmes.dat → selecao_por_substituicao() → particao_X.dat
particao_X.dat → intercalacao_arvore_vencedores() → filmes_ordenado.dat
```

### **3. Sistema Hash:**
```
filmes.dat → insereFilme() → hash_filmes.dat + hash_listas.dat
```

---

## 🎯 PARTES DO TRABALHO

### **PARTE 1 - ESTRUTURAS E OPERAÇÕES BÁSICAS:**
- ✅ Estruturas de dados (Funcionario, Filme, Locacao)
- ✅ Bases desordenadas
- ✅ Busca sequencial e binária
- ✅ Ordenação em disco (Bubble Sort)
- ✅ Operações de interação entre entidades

### **PARTE 2 - ORDENAÇÃO EXTERNA:**
- ✅ Seleção por Substituição
- ✅ Árvore de Vencedores
- ✅ Logs de ordenação
- ✅ Relatório de análise

### **PARTE 3 - TABELAS HASH:**
- ✅ Tabelas Hash com encadeamento
- ✅ Funções de buscar, inserir e remover
- ✅ Aplicado para entidade Filmes

---

## 🔧 FUNÇÕES PRINCIPAIS

### **Funcionários (funcionarios.c):**
- `adicionarFuncionario()` - Adiciona funcionário
- `removerFuncionario()` - Remove funcionário
- `listarFuncionarios()` - Lista todos
- `buscaSequencialFuncionario()` - Busca sequencial
- `buscaBinariaFuncionario()` - Busca binária
- `ordenarFuncionariosPorCodigo()` - Bubble Sort
- `gerarFuncionariosAleatorios()` - Gera dados aleatórios

### **Filmes (filmes.c):**
- `adicionarFilme()` - Adiciona filme
- `removerFilme()` - Remove filme
- `listarFilmes()` - Lista todos
- `buscaSequencialFilme()` - Busca sequencial
- `buscaBinariaFilme()` - Busca binária
- `ordenarFilmesPorCodigo()` - Bubble Sort
- `gerarFilmesAleatorios()` - Gera dados aleatórios
- `hash_buscar()` - Busca na hash
- `hash_inserir()` - Insere na hash
- `hash_remover()` - Remove da hash

### **Locações (locacoes.c):**
- `criarLocacao()` - Cria locação
- `finalizarLocacao()` - Finaliza locação
- `listarLocacoes()` - Lista todas
- `listarLocacoesPorFuncionario()` - Por funcionário
- `listarLocacoesPorFilme()` - Por filme
- `ordenarLocacoesPorData()` - Ordena por data
- `ordenarLocacoesPorCodigoFuncionarioFilme()` - Ordena por códigos

### **Hash (hash.c):**
- `hash()` - Função hash
- `initTabela()` - Inicializa tabela
- `insereFilme()` - Insere filme
- `buscaFilme()` - Busca filme
- `removeFilme()` - Remove filme
- `printaTabela()` - Imprime tabela

### **Ordenação Externa (particiona_filmes.c):**
- `selecao_por_substituicao_filmes()` - Cria partições
- `intercalacao_arvore_vencedores()` - Intercala partições
- `le_filme()` - Lê filme do arquivo
- `imprime_filme()` - Imprime filme

---

## 🎮 MENU PRINCIPAL

### **PARTE 1 - ESTRUTURAS E OPERAÇÕES BÁSICAS:**
- **Funcionários:** 1-5
- **Filmes:** 6-10
- **Locações:** 11-18

### **PARTE 2 - ORDENAÇÃO EXTERNA:**
- **Filmes:** 19-23

### **PARTE 3 - TABELAS HASH:**
- **Filmes:** 24-28

---

## 💾 MEMÓRIA SECUNDÁRIA

### **Princípio:**
- **Dados persistentes** em arquivos .dat
- **Mínimo uso** de memória principal
- **Operações diretas** em disco

### **Implementação:**
- `fopen()`, `fread()`, `fwrite()`, `fclose()`
- `fseek()` para posicionamento
- Buffers mínimos para ordenação externa

---

## 🚀 COMO USAR PARA APRESENTAÇÃO

### **1. Preparação:**
```bash
# Limpar dados antigos
del *.dat
del log_ordenacao.txt

# Gerar dados
# 100 funcionários
# 200 filmes
# 150 locações
```

### **2. Demonstração Parte 1:**
- Mostrar estruturas
- Demonstrar buscas
- Mostrar ordenação

### **3. Demonstração Parte 2:**
- Gerar partições
- Intercalar partições
- Mostrar resultado ordenado

### **4. Demonstração Parte 3:**
- Inicializar hash
- Inserir filmes
- Buscar filmes
- Imprimir tabela

---

## ⚠️ PONTOS IMPORTANTES

### **Performance:**
- Geração de muitos dados pode ser lenta (O(n²))
- Use 100-500 registros para demonstração

### **Padrão da Professora:**
- Mantido exatamente como original
- Busca sequencial para verificação de unicidade
- Estruturas e algoritmos conforme especificado

### **Arquivos de Log:**
- `log_ordenacao.txt` - Logs da ordenação externa
- `log_ordenacao_relatorio.txt` - Relatório de análise

---

## 🎯 RESUMO PARA APRESENTAÇÃO

**O sistema implementa:**
1. **Estruturas de dados** para gestão de filmes
2. **Algoritmos de busca** sequencial e binária
3. **Ordenação externa** com seleção por substituição e árvore de vencedores
4. **Tabelas hash** com encadeamento para acesso rápido
5. **Operações CRUD** completas para todas as entidades
6. **Persistência** em memória secundária

**Tudo seguindo exatamente o padrão e requisitos da professora!** 🎉
