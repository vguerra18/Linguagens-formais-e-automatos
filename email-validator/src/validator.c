#include <stdio.h>
#include <stdlib.h>

typedef struct Transicao {
    char simbolo;
    char* estado_destino;
    struct Transicao* proxima;
} Transicao;

typedef struct Estado {
    char* nome;
    int eh_inicial;
    int eh_final;
    Transicao* transicoes;
    struct Estado* proximo;
} Estado;

typedef struct {
    Estado* estados;
    Estado* estado_inicial;
} AFD;

int obter_tamanho_string(const char* str) {
    int tamanho = 0;
    while (str[tamanho] != '\0') {
        tamanho++;
    }
    return tamanho;
}

void copiar_string(char* destino, const char* origem) {
    int i = 0;
    while (origem[i] != '\0') {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}

int comparar_strings(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return 0;
        }
        i++;
    }
    return str1[i] == str2[i];
}

char* alocar_string(const char* origem) {
    int tamanho = obter_tamanho_string(origem);
    char* nova_string = (char*)malloc((tamanho + 1) * sizeof(char));
    if (nova_string == NULL) {
        printf("Erro: Falha na alocacao de memoria para string\n");
        exit(1);
    }
    copiar_string(nova_string, origem);
    return nova_string;
}

Estado* criar_estado(const char* nome, int eh_inicial, int eh_final) {
    Estado* novo_estado = (Estado*)malloc(sizeof(Estado));
    if (novo_estado == NULL) {
        printf("Erro: Falha na alocacao de memoria para estado\n");
        exit(1);
    }
    
    novo_estado->nome = alocar_string(nome);
    novo_estado->eh_inicial = eh_inicial;
    novo_estado->eh_final = eh_final;
    novo_estado->transicoes = NULL;
    novo_estado->proximo = NULL;
    
    return novo_estado;
}

Transicao* criar_transicao(char simbolo, const char* estado_destino) {
    Transicao* nova_transicao = (Transicao*)malloc(sizeof(Transicao));
    if (nova_transicao == NULL) {
        printf("Erro: Falha na alocacao de memoria para transicao\n");
        exit(1);
    }
    
    nova_transicao->simbolo = simbolo;
    nova_transicao->estado_destino = alocar_string(estado_destino);
    nova_transicao->proxima = NULL;
    
    return nova_transicao;
}

void adicionar_transicao(Estado* estado, char simbolo, const char* estado_destino) {
    Transicao* nova_transicao = criar_transicao(simbolo, estado_destino);
    
    if (estado->transicoes == NULL) {
        estado->transicoes = nova_transicao;
    } else {
        Transicao* atual = estado->transicoes;
        while (atual->proxima != NULL) {
            atual = atual->proxima;
        }
        atual->proxima = nova_transicao;
    }
}

Estado* buscar_estado(AFD* afd, const char* nome) {
    Estado* atual = afd->estados;
    while (atual != NULL) {
        if (comparar_strings(atual->nome, nome)) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

Estado* adicionar_estado_afd(AFD* afd, const char* nome, int eh_inicial, int eh_final) {
    Estado* estado_existente = buscar_estado(afd, nome);
    if (estado_existente != NULL) {
        if (eh_inicial) estado_existente->eh_inicial = 1;
        if (eh_final) estado_existente->eh_final = 1;
        return estado_existente;
    }
    
    Estado* novo_estado = criar_estado(nome, eh_inicial, eh_final);
    
    if (afd->estados == NULL) {
        afd->estados = novo_estado;
    } else {
        Estado* atual = afd->estados;
        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }
        atual->proximo = novo_estado;
    }
    
    if (eh_inicial) {
        afd->estado_inicial = novo_estado;
    }
    
    return novo_estado;
}

void processar_linha_csv(AFD* afd, const char* linha) {
    char nome_estado[100];
    char simbolo;
    char estado_destino[100];
    int eh_inicial = 0;
    int eh_final = 0;
    int i = 0, j = 0;
    
    if (linha[i] == '-' && linha[i+1] == '>') {
        eh_inicial = 1;
        i += 2;
    }
    
    if (linha[i] == '*') {
        eh_final = 1;
        i++;
    }
    
    j = 0;
    while (linha[i] != ',' && linha[i] != '\0' && linha[i] != '\n') {
        nome_estado[j++] = linha[i++];
    }
    nome_estado[j] = '\0';
    
    if (linha[i] == '\0' || linha[i] == '\n') {
        adicionar_estado_afd(afd, nome_estado, eh_inicial, eh_final);
        return;
    }
    
    i++; 
    simbolo = linha[i];

    if (simbolo == '-') {
        adicionar_estado_afd(afd, nome_estado, eh_inicial, eh_final);
        return;
    }
    
    i += 2; 

    j = 0;
    while (linha[i] != '\0' && linha[i] != '\n' && linha[i] != '\r') {
        estado_destino[j++] = linha[i++];
    }
    estado_destino[j] = '\0';

    Estado* estado_origem = adicionar_estado_afd(afd, nome_estado, eh_inicial, eh_final);
    adicionar_estado_afd(afd, estado_destino, 0, 0);
    adicionar_transicao(estado_origem, simbolo, estado_destino);
}

AFD* carregar_afd_csv(const char* nome_arquivo) {
    FILE* arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        printf("Erro: Nao foi possivel abrir o arquivo %s\n", nome_arquivo);
        exit(1);
    }
    
    AFD* afd = (AFD*)malloc(sizeof(AFD));
    if (afd == NULL) {
        printf("Erro: Falha na alocacao de memoria para AFD\n");
        exit(1);
    }
    
    afd->estados = NULL;
    afd->estado_inicial = NULL;
    
    char linha[500];
    while (fgets(linha, sizeof(linha), arquivo)) {
        /* Ignorar linhas vazias */
        if (linha[0] == '\n' || linha[0] == '\r') continue;
        
        processar_linha_csv(afd, linha);
    }
    
    fclose(arquivo);
    return afd;
}

int executar_afd(AFD* afd, const char* entrada) {
    if (afd->estado_inicial == NULL) {
        return 0;
    }
    
    Estado* estado_atual = afd->estado_inicial;
    int i = 0;
    
    while (entrada[i] != '\0') {
        char simbolo_atual = entrada[i];
        Transicao* transicao_encontrada = NULL;

        Transicao* transicao = estado_atual->transicoes;
        while (transicao != NULL) {
            if (transicao->simbolo == simbolo_atual) {
                transicao_encontrada = transicao;
                break;
            }
            transicao = transicao->proxima;
        }
        
        if (transicao_encontrada == NULL) {
            return 0;
        }

        estado_atual = buscar_estado(afd, transicao_encontrada->estado_destino);
        if (estado_atual == NULL) {
            return 0;
        }
        
        i++;
    }

    return estado_atual->eh_final;
}

void processar_emails(AFD* afd, const char* arquivo_entrada, const char* arquivo_saida) {
    FILE* entrada = fopen(arquivo_entrada, "r");
    if (entrada == NULL) {
        printf("Erro: Nao foi possivel abrir o arquivo %s\n", arquivo_entrada);
        exit(1);
    }
    
    FILE* saida = fopen(arquivo_saida, "w");
    if (saida == NULL) {
        printf("Erro: Nao foi possivel criar o arquivo %s\n", arquivo_saida);
        fclose(entrada);
        exit(1);
    }
    
    char email[500];
    while (fgets(email, sizeof(email), entrada)) {
        int i = 0;
        while (email[i] != '\0' && email[i] != '\n' && email[i] != '\r') {
            i++;
        }
        email[i] = '\0';

        if (i == 0) continue;

        int eh_valido = executar_afd(afd, email);

        fprintf(saida, "%s,%s\n", email, eh_valido ? "sim" : "nao");
    }
    
    fclose(entrada);
    fclose(saida);
}

void liberar_afd(AFD* afd) {
    Estado* estado_atual = afd->estados;
    while (estado_atual != NULL) {
        Estado* proximo_estado = estado_atual->proximo;

        Transicao* transicao_atual = estado_atual->transicoes;
        while (transicao_atual != NULL) {
            Transicao* proxima_transicao = transicao_atual->proxima;
            free(transicao_atual->estado_destino);
            free(transicao_atual);
            transicao_atual = proxima_transicao;
        }
        
        free(estado_atual->nome);
        free(estado_atual);
        estado_atual = proximo_estado;
    }
    
    free(afd);
}

int main() {
    AFD* afd = carregar_afd_csv("vinicius_mariano_interdisciplinar_afd_email.csv");

    processar_emails(afd, "t2_b1_interdisciplinar_afd_email.entrada", "vinicius_mariano_interdisciplinar_afd_email.saida");
    
    printf("Processamento concluido com sucesso!\n");

    liberar_afd(afd);
    
    return 0;
}