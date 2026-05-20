#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

typedef struct Transicao {
    char simbolo;
    char* estadoDestino;
    struct Transicao* proximo;
} Transicao;

typedef struct Estado {
    char* nome;
    int inicial;
    int final;
    Transicao* transicoes;
    struct Estado* proximo;
} Estado;

void removerQuebraLinha(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n' || str[i] == '\r') {
            str[i] = '\0';
            break;
        }
    }
}

char* alocarECopiar(const char* origem) {
    int len = 0;
    while (origem[len] != '\0') len++;
    char* destino = (char*)malloc(len + 1);
    for (int i = 0; i <= len; i++) destino[i] = origem[i];
    return destino;
}

Estado* criarEstado(char* nome, int inicial, int final) {
    Estado* e = (Estado*)malloc(sizeof(Estado));
    e->nome = nome;
    e->inicial = inicial;
    e->final = final;
    e->transicoes = NULL;
    e->proximo = NULL;
    return e;
}

Transicao* criarTransicao(char simbolo, char* destino) {
    Transicao* t = (Transicao*)malloc(sizeof(Transicao));
    t->simbolo = simbolo;
    t->estadoDestino = destino;
    t->proximo = NULL;
    return t;
}

void adicionarEstado(Estado** lista, Estado* novo) {
    if (*lista == NULL) {
        *lista = novo;
    } else {
        Estado* atual = *lista;
        while (atual->proximo) atual = atual->proximo;
        atual->proximo = novo;
    }
}

void adicionarTransicao(Estado* estado, Transicao* t) {
    if (estado->transicoes == NULL) {
        estado->transicoes = t;
    } else {
        Transicao* atual = estado->transicoes;
        while (atual->proximo) atual = atual->proximo;
        atual->proximo = t;
    }
}

int stringsIguais(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' || b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return 1;
}

Estado* buscarEstado(Estado* lista, char* nome) {
    while (lista) {
        if (stringsIguais(lista->nome, nome)) return lista;
        lista = lista->proximo;
    }
    return NULL;
}

Estado* transitar(Estado* lista, Estado* atual, char simbolo) {
    Transicao* t = atual->transicoes;
    while (t) {
        if (t->simbolo == simbolo) return buscarEstado(lista, t->estadoDestino);
        t = t->proximo;
    }
    return NULL;
}

bool validarComAFD(Estado* afd, const char* ip) {
    Estado* atual = afd;
    while (atual && !atual->inicial) atual = atual->proximo;
    if (!atual) return false;

    for (int i = 0; ip[i] != '\0'; i++) {
        if (!isdigit(ip[i]) && ip[i] != '.') return false;
        atual = transitar(afd, atual, ip[i]);
        if (!atual) return false;
    }
    return atual->final;
}

unsigned int ipParaInt(const char* ip) {
    unsigned int o1, o2, o3, o4;
    if (sscanf(ip, "%u.%u.%u.%u", &o1, &o2, &o3, &o4) != 4) return 0xFFFFFFFF;
    if (o1 > 255 || o2 > 255 || o3 > 255 || o4 > 255) return 0xFFFFFFFF;
    return (o1 << 24) | (o2 << 16) | (o3 << 8) | o4;
}

const char* classificar(unsigned int ip) {
    if (ip == 0xFFFFFFFF) return "broadcast";
    unsigned char o1 = (ip >> 24) & 0xFF;
    unsigned char o2 = (ip >> 16) & 0xFF;
    if (o1 == 0) return "corrente";
    if (o1 == 10) return "privada";
    if (o1 == 127) return "localhost";
    if (o1 == 169 && o2 == 254) return "zeroconf";
    if (o1 == 172 && o2 >= 16 && o2 <= 31) return "privada";
    if (o1 == 192 && o2 == 168) return "privada";
    if (o1 == 192 && o2 == 0) return "documentacao";
    if (o1 == 192 && o2 == 88) return "ipv6toipv4";
    if (o1 == 198 && (o2 == 18 || o2 == 19)) return "benchmark";
    if (o1 == 224) return "multicast";
    if (o1 == 39 || o1 == 128 || o1 == 191 || o1 == 223 || o1 == 240) return "reservado";
    return "publica";
}

void salvarRedePrivada(const char* ip, const char* tipo) {
    unsigned int o1, o2, o3, o4;
    sscanf(ip, "%u.%u.%u.%u", &o1, &o2, &o3, &o4);

    unsigned int mask = 0, cidr = 0;
    if (o1 == 10) {
        mask = 0xFF000000; cidr = 8;
    } else if (o1 == 172 && o2 >= 16 && o2 <= 31) {
        mask = 0xFFFF0000; cidr = 16;
    } else if (o1 == 192 && o2 == 168) {
        mask = 0xFFFFFF00; cidr = 24;
    } else {
        return; 
    }

    unsigned int ipInt = (o1 << 24) | (o2 << 16) | (o3 << 8) | o4;
    unsigned int rede = ipInt & mask;
    unsigned int bcast = rede | (~mask);
    unsigned int wildcard = ~mask;
    unsigned int hostMin = rede + 1;
    unsigned int hostMax = bcast - 1;
    unsigned int total = hostMax - hostMin + 1;

    char nome[128];
    sprintf(nome, "vinicius_mariano_interdisciplinar_afd_ip_%u.%u.%u.%u.saida", o1, o2, o3, o4);
    FILE* f = fopen(nome, "w");
    if (!f) return;

    fprintf(f, "Endereco de IP: %s\n", ip);
    fprintf(f, "Mascara de Rede: %u.%u.%u.%u\n", (mask>>24)&255, (mask>>16)&255, (mask>>8)&255, mask&255);
    fprintf(f, "CIDR: %u\n", cidr);
    fprintf(f, "Wildcard: %u.%u.%u.%u\n", (wildcard>>24)&255, (wildcard>>16)&255, (wildcard>>8)&255, wildcard&255);
    fprintf(f, "IP de Rede: %u.%u.%u.%u\n", (rede>>24)&255, (rede>>16)&255, (rede>>8)&255, rede&255);
    fprintf(f, "Broadcast: %u.%u.%u.%u\n", (bcast>>24)&255, (bcast>>16)&255, (bcast>>8)&255, bcast&255);
    fprintf(f, "Host Minimo: %u.%u.%u.%u\n", (hostMin>>24)&255, (hostMin>>16)&255, (hostMin>>8)&255, hostMin&255);
    fprintf(f, "Host Maximo: %u.%u.%u.%u\n", (hostMax>>24)&255, (hostMax>>16)&255, (hostMax>>8)&255, hostMax&255);
    fprintf(f, "Quantidade IPs: %u\n", total);

    fclose(f);
}

Estado* lerAFD(const char* arquivoNome) {
    FILE* f = fopen(arquivoNome, "r");
    if (!f) { perror("Erro AFD"); exit(1); }

    Estado* lista = NULL;
    char linha[128];
    while (fgets(linha, sizeof(linha), f)) {
        removerQuebraLinha(linha);
        char origem[32], destino[32];
        char simbolo;
        int inicial = 0, final = 0;

        if (linha[0] == '-' && linha[1] == '>') {
            inicial = 1;
            sscanf(linha + 2, "%[^,],%c,%[^\n]", origem, &simbolo, destino);
        } else if (linha[0] == '*') {
            final = 1;
            sscanf(linha + 1, "%[^,],%c,%[^\n]", origem, &simbolo, destino);
        } else {
            sscanf(linha, "%[^,],%c,%[^\n]", origem, &simbolo, destino);
        }

        Estado* e = buscarEstado(lista, origem);
        if (!e) {
            e = criarEstado(alocarECopiar(origem), inicial, final);
            adicionarEstado(&lista, e);
        } else {
            if (inicial) e->inicial = 1;
            if (final) e->final = 1;
        }

        if (simbolo != '-') {
            Transicao* t = criarTransicao(simbolo, alocarECopiar(destino));
            adicionarTransicao(e, t);
        }
    }

    fclose(f);
    return lista;
}

void processarIPs(Estado* afd, const char* entrada, const char* saida) {
    FILE* in = fopen(entrada, "r");
    FILE* out = fopen(saida, "w");
    if (!in || !out) { perror("Erro entrada/saida"); exit(1); }

    char linha[64];
    while (fgets(linha, sizeof(linha), in)) {
        removerQuebraLinha(linha);
        if (!validarComAFD(afd, linha)) {
            fprintf(out, "%s,nao,-\n", linha);
            continue;
        }

        unsigned int ip = ipParaInt(linha);
        if (ip == 0xFFFFFFFF && !(linha[0]=='2' && linha[1]=='5')) {
            fprintf(out, "%s,nao,-\n", linha);
            continue;
        }
        const char* tipo = classificar(ip);
        fprintf(out, "%s,sim,%s\n", linha, tipo);

        if (tipo[0] == 'p') { 
            salvarRedePrivada(linha, tipo);
        }
    }

    fclose(in);
    fclose(out);
}

int main() {
    Estado* afd = lerAFD("vinicius_mariano_interdisciplinar_afd_ip.csv");
    processarIPs(afd, "t3_b1_interdisciplinar_afd_ip.entrada", "vinicius_mariano_interdisciplinar_afd_ip.saida");
    printf("Finalizado.\n");
    return 0;
}
