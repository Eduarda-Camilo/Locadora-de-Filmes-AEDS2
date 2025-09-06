# Algoritmos e Tipos de Busca Usados

## Funcionarios
- **Busca Sequencial**: Usada em `buscaSequencialFuncionario()` para encontrar funcionarios por codigo
- **Busca Binaria**: Usada em `buscaBinariaFuncionario()` para encontrar funcionarios por codigo (CORRETAMENTE IMPLEMENTADA)
- **Ordenacao**: Usada em `ordenarFuncionariosPorCodigo()` para ordenar funcionarios por codigo (Bubble Sort)
- **Operacoes**: Adicionar, remover, listar, buscar por codigo (sequencial e binaria), ordenar por codigo, gerar aleatorios

## Filmes
- **Busca Sequencial**: Usada em `buscaSequencialFilme()` para encontrar filmes por codigo
- **Busca Binaria**: Usada em `buscaBinariaFilme()` para encontrar filmes por codigo (CORRETAMENTE IMPLEMENTADA)
- **Ordenacao**: Usada em `ordenarFilmesPorCodigo()` para ordenar filmes por codigo (Bubble Sort)
- **Operacoes**: Adicionar, remover, listar, buscar por codigo (sequencial e binaria), ordenar por codigo, gerar aleatorios

## Locacoes
- **Busca Sequencial**: Usada em `buscaSequencialLocacao()` para encontrar locacoes por codigo funcionario e filme
- **Busca Binaria**: Usada em `buscaBinariaLocacao()` para encontrar locacoes por codigo funcionario e filme (CORRETAMENTE IMPLEMENTADA)
- **Ordenacao por Data**: Usada em `ordenarLocacoesPorData()` para ordenar locacoes por data de inicio (Bubble Sort)
- **Ordenacao por Codigo Funcionario e Filme**: Usada em `ordenarLocacoesPorCodigoFuncionarioVeiculo()` para ordenar locacoes por codigo funcionario e filme (Bubble Sort)
- **Operacoes**: Criar, finalizar, listar todas, listar por funcionario, listar por filme, ordenar por data, ordenar por codigo funcionario e filme, buscar (sequencial e binaria), gerar aleatorias

## Caracteristicas Gerais
- **Armazenamento**: Todos os dados sao armazenados em arquivos .dat no disco
- **Busca Sequencial**: Implementada em todos os modulos - O(n)
- **Busca Binaria**: Implementada em todos os modulos - O(log n) (AGORA FUNCIONANDO CORRETAMENTE)
- **Ordenacao**: Bubble Sort implementado em todos os modulos - O(n²)
- **Simplicidade**: Codigo com algoritmos basicos de ordenacao e busca
- **Performance**: 
  - Busca sequencial: O(n) para todos os modulos
  - Busca binaria: O(log n) para todos os modulos (quando dados estao ordenados)
  - Ordenacao: O(n²) para todos os modulos
- **Uso Correto**: Busca binaria agora e usada apos ordenacao dos dados, garantindo funcionamento correto
- **Sem Memoria RAM**: Todas as operacoes sao feitas diretamente no disco usando fseek() e fread() 