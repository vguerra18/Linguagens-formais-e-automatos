# Validador de E-mail - AFD Email

## Descrição

Este projeto implementa um validador de e-mail utilizando um Autômato Finito Determinístico (AFD). O validador processa endereços de e-mail e verifica se estão em conformidade com o padrão especificado.

## Estrutura

- `src/validator.c` - Implementação principal
- `data/afd.csv` - Definição do autômato (transições de estados)
- `data/input.txt` - Arquivo com e-mails para validação
- `docs/specification.pdf` - Especificação completa da tarefa
- `docs/afd_diagram.png` - Diagrama visual do AFD

## Como Compilar

```bash
make
```

## Como Executar

```bash
./vinicius_mariano_interdisciplinar_afd_email
```

## Entrada e Saída

**Entrada:** `data/input.txt` (um e-mail por linha)

**Saída:** `vinicius_mariano_interdisciplinar_afd_email.saida` (CSV com resultado)

## Formato da Saída

```
email,resultado
usuario@dominio.com,sim
outro@teste.org,sim
invalido,nao
```

## Limpeza

```bash
make clean
```

