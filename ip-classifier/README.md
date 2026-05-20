# Classificador de IP - AFD IP

## Descrição

Este projeto implementa um validador e classificador de endereços IPv4 utilizando um Autômato Finito Determinístico (AFD). O programa valida o formato dos IPs e os classifica em categorias (público, privado, localhost, etc.).

## Estrutura

- `src/validator.c` - Implementação principal
- `data/afd.csv` - Definição do autômato (transições de estados)
- `data/input.txt` - Arquivo com IPs para validação
- `docs/specification.pdf` - Especificação completa da tarefa
- `docs/afd_diagram.png` - Diagrama visual do AFD

## Como Compilar

```bash
make
```

## Como Executar

```bash
./vinicius_mariano_interdisciplinar_afd_ip
```

## Entrada e Saída

**Entrada:** `data/input.txt` (um IP por linha)

**Saída:** `vinicius_mariano_interdisciplinar_afd_ip.saida` (CSV com resultado)

## Formato da Saída

```
ip,valido,classificacao
192.168.1.1,sim,privada
8.8.8.8,sim,publica
256.0.0.1,nao,-
127.0.0.1,sim,localhost
```

## Classificações Suportadas

- `privada` - Redes privadas (RFC 1918)
- `publica` - Endereços públicos
- `localhost` - Loopback
- `broadcast` - Broadcast
- `multicast` - Multicast
- `zeroconf` - Link-local
- `documentacao` - Faixa de documentação
- `ipv6toipv4` - Tradução IPv6 para IPv4
- `benchmark` - Benchmark
- `corrente` - Rede corrente
- `reservado` - Reservado

## Limpeza

```bash
make clean
```

