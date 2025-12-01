#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Item
{
    char nome[30];
    char tipo[20];
    int quantidade;
};

struct Item mochila[10];
// Contador de itens na mochila
int totalItens = 0;

// functions
void inserirItem();
void removerItem();
void listarItens();
void buscarItem();
void menuPrincipal();
void limparBuffer();

int main()
{
    printf(" SISTEMA DE INVENTÁRIO - MOCHILA DE LOOT \n");

    menuPrincipal();
    return 0;
}
void limparBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// Cadastrar um novo item na mochila
void inserirItem()
{
    // Verifica se a mochila está cheia
    if (totalItens >= 10)
    {
        printf("\n❌ ERRO: Mochila cheia! Não é possível adicionar mais itens.\n");
        return;
    }

    printf("\n--- CADASTRAR NOVO ITEM ---\n");

    // Pede o nome do item
    printf("Digite o nome do item: ");
    fgets(mochila[totalItens].nome, 30, stdin);
    mochila[totalItens].nome[strcspn(mochila[totalItens].nome, "\n")] = '\0'; // Remove o \n

    // Pede o tipo do item
    printf("Digite o tipo do item (arma, municao, cura, ferramenta): ");
    fgets(mochila[totalItens].tipo, 20, stdin);
    mochila[totalItens].tipo[strcspn(mochila[totalItens].tipo, "\n")] = '\0'; // Remove o \n

    // Pede a quantidade
    printf("Digite a quantidade: ");
    scanf("%d", &mochila[totalItens].quantidade);
    limparBuffer(); // Limpa o buffer após scanf

    // Valida a quantidade
    if (mochila[totalItens].quantidade <= 0)
    {
        printf("❌ Quantidade inválida!.\n");
        return;
    }

    totalItens++;
    printf(" Item '%s' cadastrado!\n", mochila[totalItens - 1].nome);
}

// Function que remove um item da mochila
void removerItem()
{
    if (totalItens == 0)
    {
        printf("\n❌ Mochila vazia! Não há itens para remover.\n");
        return;
    }

    printf("\n--- REMOVER ITEM ---\n");

    char nomeBusca[30];
    printf("Digite o nome do item a ser removido: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0'; // Remove o \n

    // Buscar item
    int indice = -1;
    for (int i = 0; i < totalItens; i++)
    {
        if (strcmp(mochila[i].nome, nomeBusca) == 0)
        {
            indice = i;
            break;
        }
    }

    if (indice == -1)
    {
        printf("❌ Item '%s' não encontrado na mochila.\n", nomeBusca);
        return;
    }

    // Informações do item que será removido
    printf(" Item encontrado:\n");
    printf("   Nome: %s\n", mochila[indice].nome);
    printf("   Tipo: %s\n", mochila[indice].tipo);
    printf("   Quantidade: %d\n", mochila[indice].quantidade);

    // Remove o item deslocando os elementos
    for (int i = indice; i < totalItens - 1; i++)
    {
        mochila[i] = mochila[i + 1];
    }

    totalItens--;
    printf("✅ Item '%s' removido com sucesso!\n", nomeBusca);
}

// Listar todos os itens da mochila
void listarItens()
{
    if (totalItens == 0)
    {
        printf("\n📭 Mochila vazia! Nenhum item cadastrado.\n");
        return;
    }

    printf("\n--- LISTA DE ITENS NA MOCHILA ---\n");
    printf("Total de itens: %d/10\n\n", totalItens);

    for (int i = 0; i < totalItens; i++)
    {
        printf("Item %d:\n", i + 1);
        printf("    Nome: %s\n", mochila[i].nome);
        printf("     Tipo: %s\n", mochila[i].tipo);
        printf("    Quantidade: %d\n", mochila[i].quantidade);
        printf("   --------------------\n");
    }
}

// busca por nome
void buscarItem()
{
    if (totalItens == 0)
    {
        printf("\n❌ Mochila vazia! Não há itens para buscar.\n");
        return;
    }

    printf("\n--- BUSCAR ITEM ---\n");

    char nomeBusca[30];
    printf("Digite o nome do item a ser buscado: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0'; // Remove o \n

    // implementação da busca sequencial
    int encontrado = 0;
    for (int i = 0; i < totalItens; i++)
    {
        if (strcmp(mochila[i].nome, nomeBusca) == 0)
        {
            printf("\n✅ Item encontrado!\n");
            printf("    Nome: %s\n", mochila[i].nome);
            printf("     Tipo: %s\n", mochila[i].tipo);
            printf("    Quantidade: %d\n", mochila[i].quantidade);
            printf("    Posição no inventário: %d\n", i + 1);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
    {
        printf("❌ Item '%s' não encontrado.\n", nomeBusca);
    }
}

// menu inicial
void menuPrincipal()
{
    int opcao;

    do
    {
        printf("\n˙⋆✮ MENU PRINCIPAL ˙⋆✮\n");
        printf("1. 🆕 Inserir item\n");
        printf("2. 🗑️  Remover item\n");
        printf("3. 📋 Listar itens\n");
        printf("4. 🔍 Buscar item\n");
        printf("5. 🚪 Sair\n");
        printf("\nEscolha uma opção (1-5): ");

        scanf("%d", &opcao);
        limparBuffer(); // Limpa o buffer após scanf

        switch (opcao)
        {
        case 1:
            inserirItem();
            break;
        case 2:
            removerItem();
            break;
        case 3:
            listarItens();
            break;
        case 4:
            buscarItem();
            break;
        case 5:
            printf("\nObrigado por usar o Sistema de Inventário!\n");
            break;
        default:
            printf("❌ E R R O R! Escolha uma opção entre 1 e 5.\n");
        }

        // pausa
        if (opcao != 5)
        {
            printf("\nEnter para continuar...");
            getchar();
        }

    } while (opcao != 5);
}