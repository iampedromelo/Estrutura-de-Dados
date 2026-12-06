# Trabalho Prático 04 - Fila do Banco

Simulação de atendimento bancário com fila geral e fila de prioridades em linguagem C, utilizando uma TAD Fila estática circular (`t_queue`).

## Integrantes do Grupo
- Pedro Henrique Rocha Melo

## Compilação e Execução

Para compilar o projeto utilizando o `makefile`:

```bash
make
```

Para executar o programa:

```bash
./meu_programa
```

### Comandos de Entrada
- `g <nome>`: adiciona um cliente na fila geral
- `p <nome>`: adiciona um cliente na fila prioritária
- `s`: libera um caixa e chama o próximo cliente respeitando a regra de até 3 prioridades seguidas
- `f`: encerra o expediente e exibe a ordem dos clientes atendidos

Para remover os arquivos compilados:

```bash
make clean
```
