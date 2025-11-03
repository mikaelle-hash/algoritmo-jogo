#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <windows.h>
#include "cJSON.h"

// Função strdup local
char *strdup_local(const char *s)
{
    char *d = malloc(strlen(s) + 1);
    if (d)
        strcpy(d, s);
    return d;
}

// Estruturas
typedef struct
{
    char *enunciado;
    char **alternativas;
    int alternativas_count;
    int resposta_correta;
    char *dica;
    int nivel;
} Pergunta;

typedef struct
{
    Pergunta *perguntas;
    int quantidade;
} Nivel;

typedef struct
{
    Nivel *niveis;
    int total_niveis;
} BancoPerguntas;

typedef struct
{
    int vida;
    int nivel_atual;
    int total_niveis;
    int usou_trocar;
    int usou_dica;
} EstadoJogador;

// Limpar buffer stdin
void limpar_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// Limpar tela
void limpar_tela()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Ler arquivo inteiro
char *ler_arquivo(const char *caminho)
{
    FILE *f = fopen(caminho, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long t = ftell(f);
    rewind(f);
    char *b = malloc(t + 1);
    fread(b, 1, t, f);
    b[t] = '\0';
    fclose(f);
    return b;
}

// Carregar perguntas do JSON
BancoPerguntas *carregar_perguntas(const char *caminho)
{
    char *texto = ler_arquivo(caminho);
    if (!texto)
        return NULL;
    cJSON *root = cJSON_Parse(texto);
    free(texto);
    if (!root || !cJSON_IsArray(root))
        return NULL;

    BancoPerguntas *b = malloc(sizeof(BancoPerguntas));
    b->total_niveis = cJSON_GetArraySize(root);
    b->niveis = calloc(b->total_niveis, sizeof(Nivel));

    for (int i = 0; i < b->total_niveis; i++)
    {
        cJSON *n = cJSON_GetArrayItem(root, i);
        if (!cJSON_IsArray(n))
            continue;

        b->niveis[i].quantidade = cJSON_GetArraySize(n);
        b->niveis[i].perguntas = malloc(sizeof(Pergunta) * b->niveis[i].quantidade);

        for (int j = 0; j < b->niveis[i].quantidade; j++)
        {
            cJSON *p = cJSON_GetArrayItem(n, j);
            cJSON *en = cJSON_GetObjectItemCaseSensitive(p, "enunciado");
            cJSON *alts = cJSON_GetObjectItemCaseSensitive(p, "alternativas");
            cJSON *r = cJSON_GetObjectItemCaseSensitive(p, "resposta_correta");
            cJSON *d = cJSON_GetObjectItemCaseSensitive(p, "dica");
            cJSON *nv = cJSON_GetObjectItemCaseSensitive(p, "nivel");

            Pergunta *P = &b->niveis[i].perguntas[j];
            P->enunciado = en ? strdup_local(en->valuestring) : strdup_local("Inválido");
            P->dica = d ? strdup_local(d->valuestring) : strdup_local("Sem dica.");
            P->nivel = nv ? nv->valueint : i + 1;
            P->resposta_correta = r ? r->valueint : 1;

            if (alts && cJSON_IsArray(alts))
            {
                int nalt = cJSON_GetArraySize(alts);
                P->alternativas_count = nalt;
                P->alternativas = malloc(sizeof(char *) * nalt);
                for (int k = 0; k < nalt; k++)
                {
                    cJSON *a = cJSON_GetArrayItem(alts, k);
                    P->alternativas[k] = strdup_local(a->valuestring);
                }
            }
        }
    }
    cJSON_Delete(root);
    return b;
}

// Liberar memória
void liberar(BancoPerguntas *b)
{
    if (!b)
        return;
    for (int i = 0; i < b->total_niveis; i++)
    {
        for (int j = 0; j < b->niveis[i].quantidade; j++)
        {
            Pergunta *p = &b->niveis[i].perguntas[j];
            free(p->enunciado);
            free(p->dica);
            for (int k = 0; k < p->alternativas_count; k++)
                free(p->alternativas[k]);
            free(p->alternativas);
        }
        free(b->niveis[i].perguntas);
    }
    free(b->niveis);
    free(b);
}

// Sorteio de pergunta
int sortear_pergunta(const Nivel *n)
{
    if (n->quantidade == 0)
        return -1;
    return rand() % n->quantidade;
}

// Caixa de texto
void caixa_texto(const char *texto)
{
    int largura = 40; // largura fixa para alinhar com os menus
    int len_texto = (int)strlen(texto);
    int padding = (largura - len_texto - 2) / 2;

    if (padding < 0) padding = 0;

    // Linha superior
    for (int i = 0; i < largura; i++)
        printf("-");
    printf("\n");

    // Linha do texto centralizado
    printf("|");
    for (int i = 0; i < padding; i++) printf(" ");
    printf("%s", texto);
    for (int i = 0; i < largura - len_texto - padding - 2; i++) printf(" ");
    printf("|\n");

    // Linha inferior
    for (int i = 0; i < largura; i++)
        printf("-");
    printf("\n");
}

// Menus e exibição
void menu_principal()
{
    caixa_texto("Jogo de Perguntas e Respostas");
    printf("| 1) Responder pergunta                |\n");
    printf("| 2) Mostrar estado do jogo            |\n");
    printf("| 3) Exibir pergunta novamente         |\n");
    printf("| 4) Sair                              |\n");
    for (int i = 0; i < 40; i++)
        printf("-");
    printf("\n");
}

void mostrar_estado(const EstadoJogador *j)
{
    caixa_texto("Estado do Jogo");
    printf("Nível atual: %d / %d\n", j->nivel_atual + 1, j->total_niveis);
    printf("Vida: %d\n", j->vida);
    printf("Trocar: %s\n", j->usou_trocar ? "Usado" : "Disponível");
    printf("Dica: %s\n", j->usou_dica ? "Usado" : "Disponível");
}

void exibir_pergunta(const Pergunta *p, int mostrar_numeros)
{
    caixa_texto("Pergunta");
    printf("%s\n\n", p->enunciado);
    for (int i = 0; i < p->alternativas_count; i++)
    {
        if (mostrar_numeros)
            printf(" %d) %s\n", i + 1, p->alternativas[i]);
        else
            printf(" %s\n", p->alternativas[i]);
    }
}

// Loop de tentativa da pergunta
void responder_pergunta(EstadoJogador *j, int *indice, BancoPerguntas *b)
{
    int respondida = 0;
    while (!respondida)
    {
        limpar_tela();
        Pergunta *p = &b->niveis[j->nivel_atual].perguntas[*indice];
        exibir_pergunta(p, 0);

        printf("\nEscolha uma opção:\n");
        printf("1) Responder\n2) Usar dica\n3) Trocar pergunta\n0) Voltar\nOpção: ");
        int op;
        if (scanf("%d", &op) != 1)
        {
            limpar_buffer();
            continue;
        }
        limpar_buffer();

        if (op == 1)
        {
            limpar_tela();
            exibir_pergunta(p, 1);
            printf("\nSua resposta: ");
            int escolha;
            if (scanf("%d", &escolha) != 1)
            {
                limpar_buffer();
                continue;
            }
            limpar_buffer();

            limpar_tela();
            if (escolha == p->resposta_correta)
            {
                printf("\n✅ Correto!\n");
                j->vida++;
                j->nivel_atual++;
                j->usou_dica = 0;
                j->usou_trocar = 0;

                if (j->nivel_atual < j->total_niveis)
                    *indice = sortear_pergunta(&b->niveis[j->nivel_atual]);

                respondida = 1;
            }
            else
            {
                printf("\n❌ Errado!\n");
                j->vida--;
                if (j->vida <= 0)
                    respondida = 1;
            }
            printf("\nPressione Enter para continuar...");
            getchar();
        }
        else if (op == 2)
        {
            limpar_tela();
            if (!j->usou_dica)
            {
                j->usou_dica = 1;
                printf("💡 Dica: %s\n", p->dica);
            }
            else
                printf("Você já usou a dica desta pergunta.\n");

            printf("\nPressione Enter para continuar...");
            getchar();
        }
        else if (op == 3)
        {
            limpar_tela();
            if (!j->usou_trocar)
            {
                int novo_indice = sortear_pergunta(&b->niveis[j->nivel_atual]);
                while (novo_indice == *indice && b->niveis[j->nivel_atual].quantidade > 1)
                    novo_indice = sortear_pergunta(&b->niveis[j->nivel_atual]);
                *indice = novo_indice;
                j->usou_trocar = 1;
                j->usou_dica = 0;
                printf("🔄 Pergunta trocada!\n");
            }
            else
                printf("Você já usou a troca nesta rodada.\n");

            printf("\nPressione Enter para continuar...");
            getchar();
        }
        else if (op == 0)
        {
            respondida = 1;
        }
        else
        {
            printf("Opção inválida.\n");
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    }
}

// Função principal
int main()
{
    setlocale(LC_ALL, "pt_BR.UTF-8");
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    srand((unsigned int)time(NULL));

    BancoPerguntas *b = carregar_perguntas("perguntas.json");
    if (!b)
    {
        printf("Erro ao carregar perguntas.\n");
        return 1;
    }

    EstadoJogador j = {1, 0, b->total_niveis, 0, 0};
    int indice = sortear_pergunta(&b->niveis[j.nivel_atual]);
    int rodando = 1;

    while (rodando)
    {
        limpar_tela();

        if (j.vida <= 0)
        {
            caixa_texto("💀 Fim de Jogo 💀");
            printf("Você perdeu todas as vidas.\n");
            break;
        }
        if (j.nivel_atual >= b->total_niveis)
        {
            caixa_texto("🏆 Vitória 🏆");
            printf("Parabéns! Você venceu!\n");
            break;
        }

        menu_principal();
        printf("Escolha uma opção: ");
        int op;
        if (scanf("%d", &op) != 1)
        {
            limpar_buffer();
            continue;
        }
        limpar_buffer();

        if (op == 1)
        {
            responder_pergunta(&j, &indice, b);
        }
        else if (op == 2)
        {
            limpar_tela();
            mostrar_estado(&j);
            printf("\nPressione Enter para continuar...");
            getchar();
        }
        else if (op == 3)
        {
            limpar_tela();
            Pergunta *p = &b->niveis[j.nivel_atual].perguntas[indice];
            exibir_pergunta(p, 1);
            printf("\nPressione Enter para continuar...");
            getchar();
        }
        else if (op == 4)
        {
            printf("Deseja sair? (s/n): ");
            char c = getchar();
            limpar_buffer();
            if (c == 's' || c == 'S')
                rodando = 0;
        }
    }

    liberar(b);
    return 0;
}
