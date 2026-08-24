#include <stdio.h>

#include <stdlib.h>

#include <string.h>

 

#define TAMANHO_TABELA 101   // tamanho da tabela hash

#define MAX_CLIENTES 100     // limite de clientes

#define TAM_NOME 50

#define TAM_TEL 20

 

// Estrutura para armazenar um cliente

typedef struct Cliente {

   char nome[TAM_NOME];

   char telefone[TAM_TEL];

   struct Cliente *next; // ponteiro para o próximo (encadeamento)

} Cliente;

 

// Tabela hash: vetor de ponteiros para Cliente

Cliente *tabela[TAMANHO_TABELA];

int qtd_clientes = 0;

 

// Inicializa a tabela com NULL

void inicializar_tabela() {

   for (int i = 0; i < TAMANHO_TABELA; i++) {

       tabela[i] = NULL;

   }

}

 

// Função de hash simples: soma dos caracteres % tamanho da tabela

unsigned int hash(const char *chave) {

   unsigned int soma = 0;

   while (*chave) {

       soma += (unsigned char)(*chave);

       chave++;

   }

   return soma % TAMANHO_TABELA;

}

 

// Remove \n do final da string (caso exista)

void remover_newline(char *str) {

   size_t len = strlen(str);

   if (len > 0 && str[len - 1] == '\n') {

       str[len - 1] = '\0';

   }

}

 

// Insere um novo cliente na tabela

void inserir_cliente() {

   if (qtd_clientes >= MAX_CLIENTES) {

       printf("Limite máximo de clientes (%d) atingido!\n", MAX_CLIENTES);

       return;

   }

 

   char nome[TAM_NOME];

   char telefone[TAM_TEL];

 

   printf("Digite o nome do cliente: ");

   fgets(nome, sizeof(nome), stdin);

   remover_newline(nome);

 

   printf("Digite o telefone do cliente: ");

   fgets(telefone, sizeof(telefone), stdin);

   remover_newline(telefone);

 

   // Cria novo nó

   Cliente *novo = (Cliente *)malloc(sizeof(Cliente));

   if (novo == NULL) {

       printf("Erro de memória ao inserir cliente!\n");

       return;

   }

   strcpy(novo->nome, nome);

   strcpy(novo->telefone, telefone);

   novo->next = NULL;

 

   // Calcula índice na tabela

   unsigned int indice = hash(nome);

 

   // Insere no início da lista encadeada daquela posição

   novo->next = tabela[indice];

   tabela[indice] = novo;

 

   qtd_clientes++;

 

   printf("Cliente inserido com sucesso!\n");

}

 

// Busca um cliente pelo nome

void buscar_cliente() {

   char nome[TAM_NOME];

 

   printf("Digite o nome do cliente para buscar: ");

   fgets(nome, sizeof(nome), stdin);

   remover_newline(nome);

 

   unsigned int indice = hash(nome);

   Cliente *atual = tabela[indice];

 

   while (atual != NULL) {

       if (strcmp(atual->nome, nome) == 0) {

           printf("Cliente encontrado!\n");

           printf("Nome: %s | Telefone: %s\n", atual->nome, atual->telefone);

           return;

       }

       atual = atual->next;

   }

 

   printf("Cliente nao encontrado.\n");

}

 

// Exibe todos os clientes cadastrados

void exibir_clientes() {

   printf("\n=== LISTA DE CLIENTES CADASTRADOS ===\n");

   if (qtd_clientes == 0) {

       printf("Nenhum cliente cadastrado.\n");

       return;

   }

 

   for (int i = 0; i < TAMANHO_TABELA; i++) {

       Cliente *atual = tabela[i];

       while (atual != NULL) {

           printf("Nome: %s | Telefone: %s\n", atual->nome, atual->telefone);

           atual = atual->next;

       }

   }

}

 

// Função principal

int main() {

   int opcao;

   inicializar_tabela();

 

   do {

       printf("\n=== SISTEMA DE CLIENTES (TABELA HASH) ===\n");

       printf("1 - Inserir cliente\n");

       printf("2 - Buscar cliente pelo nome\n");

       printf("3 - Exibir todos os clientes\n");

       printf("4 - Sair\n");

       printf("Escolha uma opcao: ");

 

       if (scanf("%d", &opcao) != 1) {

           // caso digite algo invalido

           printf("Opcao invalida!\n");

           // limpar buffer e continuar

           int c;

           while ((c = getchar()) != '\n' && c != EOF);

           continue;

       }

 

       // consumir o \n que ficou no buffer

       getchar();

 

       switch (opcao) {

           case 1:

               inserir_cliente();

               break;

           case 2:

               buscar_cliente();

               break;

           case 3:

               exibir_clientes();

               break;

           case 4:

               printf("Saindo do sistema...\n");

               break;

           default:

               printf("Opcao invalida!\n");

       }

   } while (opcao != 4);

 

   return 0;

}

Como colocar esse código no GitHub
