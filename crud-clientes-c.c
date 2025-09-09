/*

Autor .......: Felipe Daniel da Silva
Data ........: 04/09/2025
Objetivo ....: Criar uma Tela de cadastro

*/
#include <stdio.h>
#include <windows.h>
#include <stdlib.h>

#define MAX 5

// tipo de registro do cliente
typedef struct
{
    int codigo;
    char nome[50];
    char endereco[50];
    char telefone[12];
    char cpf[16];
    char email[50];
    char dt_nascimento[11];
} reg_clientes;

typedef struct
{
    reg_clientes clie[MAX];
    int inicio;
    int fim;
} Lista;

// Funcao para posicionar o cursor em um determinado ponto da Tela
void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = (short)x;
    coord.Y = (short)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Tela Padrao
void tela()
{
    system("cls");
    int l;
    for (l = 1; l < 25; l++)
    {
        gotoxy(01, l);
        printf("|");
        gotoxy(80, l);
        printf("|");
    }
    gotoxy(01, 01);
    printf("+------------------------------------------------------------------------------+");
    gotoxy(01, 04);
    printf("+------------------------------------------------------------------------------+");
    gotoxy(01, 22);
    printf("+------------------------------------------------------------------------------+");
    gotoxy(01, 24);
    printf("+------------------------------------------------------------------------------+");

    gotoxy(03, 02);
    printf("UNICV");
    gotoxy(61, 02);
    printf("Estrutura de Dados");

    gotoxy(68, 03);
    printf("Prof.Rodney");

    //gotoxy(02, 23);
    //printf("MSG.:");
}
// Funcao da Tela de Cliente
void tela_cliente()
{
    gotoxy(10, 7);
    printf("1 - Codigo......:");
    gotoxy(10, 9);
    printf("2 - Nome........:");
    gotoxy(10, 11);
    printf("3 - Endereco....:");
    gotoxy(10, 13);
    printf("4 - Telefone....: ");
    gotoxy(10, 15);
    printf("5 - CPF.........:");
    gotoxy(10, 17);
    printf("6 - E-mail......: ");
    gotoxy(10, 19);
    printf("7 - Data Nascimento.: ");
}

// Funcao que Limpa a linha das mensagens
void limpa_msg()
{
    gotoxy(02, 23);
    printf("                                                              ");
}

// Funcao que pesquisa cliente pelo codigo
int pesquisa(Lista *L, int codigo)
{
    int i;
    for (i = 0; i < L->fim; i++)
    {
        if (L->clie[i].codigo == codigo)
        {
            return i;
        }
    }
    return -1;
}

// Funcao que cadastra Cliente
void cadastra_cliente(Lista *L)
{
    reg_clientes reg_clie;
    int resp;
    int result;

    do
    {
        do
        {
            tela();
            gotoxy(30, 03);
            printf("CADASTRA CLIENTE");
            tela_cliente();
            gotoxy(07, 23);
            printf("Digite 0 para Sair.");
            gotoxy(33, 7);
            scanf("%d", &reg_clie.codigo);
            result = pesquisa(L, reg_clie.codigo);
            if ((result != -1) && (reg_clie.codigo != 0))
            {
                limpa_msg();
                gotoxy(07, 23);
                printf("Cliente ja Cadastrado..");
                getchar();
                limpa_msg();
            }
        } while ((result != -1) && (reg_clie.codigo != 0));

        if (reg_clie.codigo != 0)
        {
            gotoxy(33, 9);
            fflush(stdin);
            fgets(reg_clie.nome, 50, stdin);
            gotoxy(33, 11);
            fflush(stdin);
            fgets(reg_clie.endereco, 50, stdin);
            gotoxy(33, 13);
            fflush(stdin);
            fgets(reg_clie.telefone, 12, stdin);
            gotoxy(33, 15);
            fflush(stdin);
            fgets(reg_clie.cpf, 16, stdin);
            gotoxy(33, 17);
            fflush(stdin);
            fgets(reg_clie.email, 50, stdin);
            gotoxy(33, 19);
            fflush(stdin);
            fgets(reg_clie.dt_nascimento, 50, stdin);
            gotoxy(07, 23);
            printf("Deseja Salvar os Dados (1=sim  | 2=Nao).: ");
            scanf("%d", &resp);
            if (resp == 1)
            {
                if (L->fim == MAX)
                {
                    limpa_msg();
                    gotoxy(07, 23);
                    printf("Nao e possivel Inserir. Lista Cheia");
                }
                else
                {
                    L->clie[L->fim] = reg_clie;
                    L->fim++;
                    limpa_msg();
                    gotoxy(07, 23);
                    printf("Cliente cadastrado com sucesso...");
                }
                getchar();
            }
        }
        limpa_msg();
        gotoxy(07, 23);
        printf("Deseja cadastrar outro (1=sim  | 2=Nao).: ");
        scanf("%d", &resp);
    } while (resp == 1);
}

// Funcao que Consulta Cliente
void consulta_cliente(Lista *L)
{
    reg_clientes reg_clie;
    int resp;
    int result;

    do
    {
        do
        {
            tela();
            gotoxy(30, 3);
            printf("CONSULTA CLIENTE");
            tela_cliente();

            gotoxy(7, 23);
            printf("Digite 0 para Sair.");
            gotoxy(33, 7);
            scanf("%d", &reg_clie.codigo);
            result = pesquisa(L, reg_clie.codigo);
            if ((result == -1) && (reg_clie.codigo != 0))
            {
                limpa_msg();
                gotoxy(7, 23);
                printf("Cliente NAO Cadastrado..");
                getchar();
                
            }
        } while ((result == -1) && (reg_clie.codigo != 0));

        if (reg_clie.codigo != 0)
        {
            reg_clie = L->clie[result];
            gotoxy(33, 9);
            printf("%s", reg_clie.nome);
            gotoxy(33, 11);
            printf("%s", reg_clie.endereco);
            gotoxy(33, 13);
            printf("%s", reg_clie.cpf);
            gotoxy(33, 15);
            printf("%s", reg_clie.telefone);
            gotoxy(33, 17);
            printf("%s", reg_clie.email);
            gotoxy(33, 19);
            printf("%s", reg_clie.dt_nascimento);
            limpa_msg();
            gotoxy(07, 23);
            printf("Deseja Consultar outro (1=sim; 2=Nao).: ");
            scanf("%d", &resp);
        }
    } while (resp == 1);
}


// Funcao que Altera Cliente
void altera_cliente(Lista *L)
{
    int codigoBusca;
    int result;
    int op;

    tela();
    gotoxy(30, 03);
    printf("ALTERA CLIENTE");

    // Limpa a tela para a primeira busca
    limpa_msg();
    gotoxy(07, 23);
    printf("Digite o codigo do cliente para alterar: ");
    scanf("%d", &codigoBusca);
    getchar(); // Limpa o buffer do teclado

    // Procura o cliente
    result = pesquisa(L, codigoBusca);

    if (result == -1)
    {
        limpa_msg();
        gotoxy(07, 23);
        printf("Cliente NAO Cadastrado..");
        getchar(); // Espera a tecla do usuário
        return;  // Retorna para o menu principal
    }

    // Se o cliente for encontrado, trabalha diretamente com o ponteiro
    reg_clientes *clienteParaAlterar = &L->clie[result];
    int continuarAlterando = 1;

    do
    {
        tela();
        gotoxy(30, 03);
        printf("ALTERA CLIENTE");
        // Exibe os dados atuais do cliente
        gotoxy(10, 7);
        printf("Codigo...........: %d", clienteParaAlterar->codigo);
        gotoxy(10, 9);
        printf("1 - Nome.............: %s", clienteParaAlterar->nome);
        gotoxy(10, 11);
        printf("2 - Endereco.........: %s", clienteParaAlterar->endereco);
        gotoxy(10, 13);
        printf("3 - Telefone.........: %s", clienteParaAlterar->telefone);
        gotoxy(10, 15);
        printf("4 - CPF..............: %s", clienteParaAlterar->cpf);
        gotoxy(10, 17);
        printf("5 - E-mail...........: %s", clienteParaAlterar->email);
        gotoxy(10, 19);
        printf("6 - Data Nascimento..: %s", clienteParaAlterar->dt_nascimento);
        gotoxy(10, 21);
        printf("7 - Voltar sem salvar");

        limpa_msg();
        gotoxy(07, 23);
        printf("Digite a opcao que deseja alterar (ou 7 para sair).: ");
        scanf("%d", &op);
        getchar(); // Limpa o buffer do teclad        // Verifica a opcao e pede a nova entrada
        switch (op)
        {
        case 1:
            gotoxy(33, 9);
            fflush(stdin);
            fgets(clienteParaAlterar->nome, 50, stdin);
            break;
        case 2:
            gotoxy(33, 11);
            fflush(stdin);
            fgets(clienteParaAlterar->endereco, 50, stdin);
            break;
        case 3:
            gotoxy(33, 13);
            fflush(stdin);
            fgets(clienteParaAlterar->telefone, 12, stdin);
            break;
        case 4:
            gotoxy(33, 15);
            fflush(stdin);
            fgets(clienteParaAlterar->cpf, 16, stdin);
            break;
        case 5:
            gotoxy(33, 17);
            fflush(stdin);
            fgets(clienteParaAlterar->email, 50, stdin);
            break;
        case 6:
            gotoxy(33, 19);
            fflush(stdin);
            fgets(clienteParaAlterar->dt_nascimento, 50, stdin);
            break;
        case 7:
            continuarAlterando = 0; // Sai do loop
            break;
        default:
            limpa_msg();
            gotoxy(07, 23);
            printf("Opcao Invalida. Pressione Enter para tentar novamente.");
            getchar();
        }

    } while (continuarAlterando);

    limpa_msg();
    gotoxy(07, 23);
    printf("Alteracoes concluidas. Pressione Enter para voltar ao menu.");
    getchar();
}

// Funcao que Exclui Cliente
void exclui_cliente(Lista *L)
{
    tela();
    gotoxy(30, 03);
    printf("EXCLUI CLIENTE");

    int codigoBusca;
    int posicao;
    int certeza;

    gotoxy(10, 10);
    printf("Digite o codigo do cliente que quer excluir.: ");
    scanf("%d", &codigoBusca);
    getchar();

    posicao = pesquisa(L, codigoBusca);

    if (posicao == -1)
    {
        gotoxy(10, 12);
        printf("Cliente NAO Cadastrado.");
        gotoxy(10, 13);
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }

    // Cliente encontrado, exibe os dados para confirmacao
    gotoxy(10, 12);
    printf("Cliente encontrado: Codigo: %d ", L->clie[posicao].codigo);
    gotoxy(10, 13);
    printf("Nome: %s", L->clie[posicao].nome);
    gotoxy(10, 14);
    printf("Cpf: %s", L->clie[posicao].cpf);

    gotoxy(7, 23);
    printf("Tem certeza que deseja excluir este cliente? (1=Sim / 2=Nao): ");
    scanf("%d", &certeza);
    getchar();

    if (certeza == 1)
    {
        // Logica para excluir o cliente e compactar a lista
        for (int i = posicao; i < L->fim - 1; i++) {
            L->clie[i] = L->clie[i + 1];
        }

        L->fim--;
        memset(&L->clie[L->fim], 0, sizeof(reg_clientes));

        tela();
        gotoxy(10, 12);
        printf("Cliente excluido com sucesso.");
    }
    else
    {
        tela();
        gotoxy(10, 12);
        printf("Operacao cancelada.");
    }

    gotoxy(10, 13);
    printf("Pressione Enter para continuar...");
    getchar();
    return;
}

// Programa Principal
int main()
{
    // Declara as Variaveis
    Lista L;
    L.inicio = 0;
    L.fim = 0;
    int opcao;

    do
    {
        tela();
        gotoxy(30, 03);
        printf("MENU PRINCIPAL");
        // Mostrar as opcoes do Menu
        gotoxy(30, 8);
        printf("1 - Cadastra Clientes");
        gotoxy(30, 10);
        printf("2 - Consulta Clientes");
        gotoxy(30, 12);
        printf("3 - Altera Clientes");
        gotoxy(30, 14);
        printf("4 - Exclui Clientes");
        gotoxy(30, 16);
        printf("5 - Finalizar o Programa");
        gotoxy(07, 23);
        printf("Digite sua opcao.: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            cadastra_cliente(&L);
            break;
        case 2:
            consulta_cliente(&L);
            break;
        case 3:
            altera_cliente(&L);
            break;
        case 4:
            exclui_cliente(&L);
            break;
        }
    } while (opcao != 5);

    return 0;
}
