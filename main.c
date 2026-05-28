#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>

#ifdef _WIN32
    #define LIMPAR_TELA() system("cls")
    #define strcasecmp stricmp
#else
    #define LIMPAR_TELA() system("clear")
#endif

typedef struct {
    char nome[50];
    int idade;
    char email[50];
} Cliente;

// Protótipos das funções
void cadastrarCliente(Cliente **lista, int *total);
void listarClientes(Cliente *lista, int total);
void buscarCliente(Cliente *lista, int total);
void aguardarUsuario();

int main() {
    setlocale(LC_ALL, "Portuguese");

    Cliente *clientes = NULL;
    int totalClientes = 0;
    int opcao;

    do {
        LIMPAR_TELA();

        printf("===========================================\n");
        printf("   SISTEMA DE GESTAO DINAMICA DE CLIENTES  \n");
        printf("===========================================\n");
        printf(" [1] Cadastrar Novo Cliente\n");
        printf(" [2] Listar Clientes\n");
        printf(" [3] Buscar Cliente por Nome\n");
        printf(" [0] Sair\n");
        printf("===========================================\n");
        printf("Digite a opcao desejada: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nOpcao invalida!\n");

            while (getchar() != '\n');

            aguardarUsuario();
            continue;
        }

        getchar();

        switch(opcao) {

            case 1:
                cadastrarCliente(&clientes, &totalClientes);
                break;

            case 2:
                listarClientes(clientes, totalClientes);
                break;

            case 3:
                buscarCliente(clientes, totalClientes);
                break;

            case 0:
                printf("\nLiberando memoria...\n");

                free(clientes);
                clientes = NULL;

                printf("Sistema encerrado com sucesso!\n");
                break;

            default:
                printf("\nOpcao inexistente!\n");
                aguardarUsuario();
        }

    } while(opcao != 0);

    return 0;
}

// FUNCAO CADASTRAR CLIENTE
void cadastrarCliente(Cliente **lista, int *total) {

    LIMPAR_TELA();

    printf("===========================================\n");
    printf("           CADASTRO DE CLIENTE             \n");
    printf("===========================================\n");

    int novaCapacidade = *total + 1;

    Cliente *temp = (Cliente *) realloc(*lista,
                    novaCapacidade * sizeof(Cliente));

    if (temp == NULL) {
        printf("Erro de memoria!\n");
        aguardarUsuario();
        return;
    }

    *lista = temp;

    printf("Nome Completo: ");
    fgets((*lista)[*total].nome, 50, stdin);

    (*lista)[*total].nome[
        strcspn((*lista)[*total].nome, "\n")
    ] = '\0';

    do {

        printf("Idade........: ");

        if (scanf("%d", &(*lista)[*total].idade) != 1) {

            printf("Digite apenas numeros!\n");

            while (getchar() != '\n');

            (*lista)[*total].idade = -1;
            continue;
        }

        getchar();

        if ((*lista)[*total].idade <= 0) {
            printf("Idade invalida!\n");
        }

    } while ((*lista)[*total].idade <= 0);

    do {

        printf("E-mail.......: ");

        fgets((*lista)[*total].email, 50, stdin);

        (*lista)[*total].email[
            strcspn((*lista)[*total].email, "\n")
        ] = '\0';

        if (strchr((*lista)[*total].email, '@') == NULL) {
            printf("E-mail invalido! Deve conter @\n");
        }

    } while (strchr((*lista)[*total].email, '@') == NULL);

    (*total)++;

    printf("===========================================\n");
    printf("Cliente cadastrado com sucesso!\n");
    printf("===========================================\n");

    aguardarUsuario();
}

// FUNCAO LISTAR CLIENTES
void listarClientes(Cliente *lista, int total) {

    LIMPAR_TELA();

    printf("=========================================================================\n");
    printf("                         LISTA DE CLIENTES                               \n");
    printf("=========================================================================\n");

    if (total == 0) {

        printf("Nenhum cliente cadastrado.\n");

        printf("=========================================================================\n");

        aguardarUsuario();
        return;
    }

    printf("%-4s | %-25s | %-5s | %-30s\n",
           "ID", "NOME", "IDADE", "EMAIL");

    printf("-------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {

        printf("%03d  | %-25s | %-5d | %-30s\n",
               i + 1,
               lista[i].nome,
               lista[i].idade,
               lista[i].email);
    }

    printf("=========================================================================\n");
    printf("Total de clientes: %d\n", total);
    printf("=========================================================================\n");

    aguardarUsuario();
}

// FUNCAO BUSCAR CLIENTE
void buscarCliente(Cliente *lista, int total) {

    LIMPAR_TELA();

    printf("===========================================\n");
    printf("            BUSCAR CLIENTE                 \n");
    printf("===========================================\n");

    if (total == 0) {

        printf("Nao ha clientes cadastrados.\n");

        aguardarUsuario();
        return;
    }

    char busca[50];
    int encontrado = 0;

    printf("Digite o nome do cliente: ");

    fgets(busca, 50, stdin);

    busca[strcspn(busca, "\n")] = '\0';

    printf("\nResultado da busca:\n");
    printf("-------------------------------------------\n");

    for (int i = 0; i < total; i++) {

        if (strcasecmp(lista[i].nome, busca) == 0) {

            printf("ID    : %03d\n", i + 1);
            printf("Nome  : %s\n", lista[i].nome);
            printf("Idade : %d\n", lista[i].idade);
            printf("Email : %s\n", lista[i].email);

            printf("-------------------------------------------\n");

            encontrado = 1;
        }
    }

    if (!encontrado) {

        printf("Cliente nao encontrado.\n");
        printf("-------------------------------------------\n");
    }

    aguardarUsuario();
}

// FUNCAO AGUARDAR USUARIO
void aguardarUsuario() {

    printf("\nPressione ENTER para continuar...");
    getchar();
}