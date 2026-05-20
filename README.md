# Linguagens Formais e Autômatos - Projetos AFD

Repositório com dois projetos acadêmicos da disciplina de Linguagens Formais e Autômatos. Ambos implementam Autômatos Finitos Determinísticos (AFD) em linguagem C para resolver problemas reais de validação.

## 📋 Visão Geral dos Projetos

### 1. Validador de E-mail (AFD Email)
Valida endereços de e-mail utilizando um Autômato Finito Determinístico que implementa as regras de formato de e-mail.

- **Validação**: Formato de endereço de e-mail
- **Entrada**: Arquivo de texto com um e-mail por linha
- **Saída**: Arquivo CSV com e-mail e resultado da validação
- **Implementação**: AFD com múltiplos estados e transições

### 2. Classificador de IP (AFD IP)
Valida e classifica endereços IPv4 utilizando um Autômato Finito Determinístico.

- **Validação**: Formato de endereço IPv4
- **Classificação**: IP em categorias (público, privado, localhost, etc.)
- **Entrada**: Arquivo de texto com um endereço IP por linha
- **Saída**: Arquivo CSV com IP, validade e classificação
- **Recurso Avançado**: Gera informações de sub-rede para redes privadas

**Categorias de Classificação:**
- `privada` - Redes privadas (RFC 1918: 10.0.0.0, 172.16.0.0, 192.168.0.0)
- `publica` - Endereços IPv4 públicos
- `localhost` - Loopback (127.x.x.x)
- `broadcast` - Endereço de broadcast
- `multicast` - Multicast (224.x.x.x)
- `zeroconf` - Link-local (169.254.x.x)
- `documentacao` - Documentação (192.0.2.x)
- `ipv6toipv4` - Tradução IPv6 para IPv4
- `benchmark` - Testes de benchmark
- `corrente` - Rede corrente
- `reservado` - Reservado

## 📁 Estrutura de Diretórios

```
formal-languages-automata/
├── README.md
├── .gitignore
├── email-validator/
│   ├── Makefile
│   ├── src/
│   │   └── validator.c           # Implementação principal
│   ├── data/
│   │   ├── afd.csv              # Transições do AFD
│   │   └── input.txt            # Arquivo de entrada
│   ├── docs/
│   │   ├── specification.pdf    # Especificação da tarefa
│   │   └── afd_diagram.png      # Diagrama visual do AFD
│   └── tests/
│
├── ip-classifier/
│   ├── Makefile
│   ├── src/
│   │   └── validator.c           # Implementação principal
│   ├── data/
│   │   ├── afd.csv              # Transições do AFD
│   │   └── input.txt            # Arquivo de entrada
│   ├── docs/
│   │   ├── specification.pdf    # Especificação da tarefa
│   │   └── afd_diagram.png      # Diagrama visual do AFD
│   └── tests/
```

## 🔧 Compilação e Execução

### Validador de E-mail

```bash
cd email-validator
make
./vinicius_mariano_interdisciplinar_afd_email
```

**Saída Esperada:**
- Cria `vinicius_mariano_interdisciplinar_afd_email.saida` com resultados da validação

### Classificador de IP

```bash
cd ip-classifier
make
./vinicius_mariano_interdisciplinar_afd_ip
```

**Saída Esperada:**
- Cria `vinicius_mariano_interdisciplinar_afd_ip.saida` com resultados da classificação
- Cria arquivos separados para cada rede privada encontrada com detalhes de sub-rede

## 📊 Formato de Dados

### Formato CSV (afd.csv)

Os estados são definidos com suas transições:
```
->q0,a,q1      # Estado inicial (->), de q0 com símbolo 'a' vai para q1
q1,@,q2        # Estado regular, de q1 com símbolo '@' vai para q2
*q3,.,q4       # Estado final (*), de q3 com símbolo '.' vai para q4
```

### Formato de Entrada

Uma entrada por linha:
```
usuario@exemplo.com
admin@dominio.org
email.invalido
teste@teste.com.br
```

### Formato de Saída (CSV)

```
email,resultado
usuario@exemplo.com,sim
admin@dominio.org,sim
email.invalido,nao
teste@teste.com.br,sim
```

## 🎯 Detalhes da Implementação

### Estruturas de Dados

**Estado:**
- `nome`: Identificador do estado
- `eh_inicial` / `inicial`: Flag de estado inicial
- `eh_final` / `final`: Flag de estado final (aceitação)
- `transicoes`: Lista ligada de transições
- `proximo`: Próximo estado no AFD

**Transição:**
- `simbolo`: Caractere que dispara a transição
- `estado_destino`: Nome do estado destino
- `proxima`: Próxima transição na lista

### Fluxo do Algoritmo

1. **Carregar AFD**: Ler definições de estados e transições do CSV
2. **Processar Entrada**: Para cada entrada no arquivo de entrada
3. **Executar AFD**: Navegar pelos estados baseado nos símbolos de entrada
4. **Verificar Aceitação**: Confirmar se o estado final é aceitador
5. **Gerar Saída**: Escrever resultado da validação/classificação

### Gerenciamento de Memória

- Alocação manual de memória com `malloc()`
- Limpeza apropriada com `free()` para todas as estruturas alocadas
- Implementação com lista ligada para estruturas de dados dinâmicas

## 🧪 Testes

Casos de teste de exemplo são fornecidos em `data/input.txt` para cada projeto.

Para testar:

```bash
cd email-validator  # ou ip-classifier
make
./vinicius_mariano_interdisciplinar_afd_email
cat vinicius_mariano_interdisciplinar_afd_email.saida
```

## 📝 Especificações das Tarefas

Ambas as tarefas fazem parte do curso de Linguagens Formais e Autômatos:

- **Tarefa 2 (E-mail)**: Especificação em `email-validator/docs/specification.pdf`
- **Tarefa 3 (IP)**: Especificação em `ip-classifier/docs/specification.pdf`

## 👨‍💻 Autor

**Vinicius Mariano**

Disciplina: Linguagens Formais e Autômatos

## 📚 Conceitos

- **Autômato Finito Determinístico (AFD)**: Modelo matemático para reconhecimento de padrões
- **Transições de Estado**: Movimento entre estados baseado nos símbolos de entrada
- **Aceitação**: Reconhecimento de cadeias válidas que terminam em estados finais
- **Teoria de Linguagens Formais**: Implementação de conceitos teóricos da Ciência da Computação

## 📄 Licença

Projeto acadêmico para fins educacionais.

---

Para dúvidas ou problemas, consulte os documentos de especificação nas pastas `docs/` de cada projeto.
