# Trabalho Prático 06 - Algoritmo de Huffman

Implementação em linguagem C do Algoritmo de Huffman para definição de codificação mínima, cálculo de taxas de compactação e decodificação.

## Integrantes do Grupo
- Pedro Henrique Rocha Melo

## Compilação e Execução

Para compilar o projeto:

```bash
make
```

Para executar o programa:

```bash
./meu_programa
```

### Comandos Disponíveis
- `add E freq`: define ou substitui a frequência do caractere `E`
- `calc`: calcula a árvore e os códigos de Huffman atuais
- `print`: exibe a tabela de frequências e códigos gerados
- `cod str`: codifica `str` e informa as taxas em relação a 8 bits e ao mínimo de bits fixos
- `dec bits`: decodifica a sequência de `0`s e `1`s
- `clear`: zera a tabela de frequências e os códigos
- `exit`: encerra o programa

Para limpar os arquivos compilados:

```bash
make clean
```
