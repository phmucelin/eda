#include <stdio.h>
#include <stdlib.h>

typedef struct filas_pilhas
{
    int num;
    struct filas_pilhas* prox;
} lista;

typedef struct Fila{
    lista* inicio;
    lista* fim;
} fila;

void armazena(fila* f, int value)
{
    lista* nova_lista = (lista*)malloc(sizeof(lista));
    nova_lista->num = value;
    nova_lista->prox = NULL;

    if(f->fim == NULL)
    {
        f->inicio = nova_lista;
        f->fim = nova_lista;
    }
    else
    {
        f->fim->prox = nova_lista;
        f->fim = nova_lista;
    }
}

int retira(fila* f)
{
    if(f->inicio == NULL)
    {
        return -1; // fila vazia
    }

    lista* x = f->inicio;
    int value = x->num;

    f->inicio = x->prox;

    if(f->inicio == NULL)
    {
        f->fim = NULL;
    }

    free(x);
    return value;
}

void imprimindo_organizado(fila* f)
{
    printf("[");

    lista* atual = f->inicio;
    while(atual != NULL)
    {
        printf("%d", atual->num);
        if(atual->prox != NULL)
        {
            printf(", ");
        }
        atual = atual->prox;
    }

    printf("]\n");
}

int main(void)
{
    FILE* arq = fopen("entrada_fila.txt", "r");
    if(arq == NULL)
    {
        printf("Erro ao abrir arquivo\n");
        return 1;
    }

    fila* f = (fila*)malloc(sizeof(fila));
    f->inicio = NULL;
    f->fim = NULL;

    char c;
    int num;

    while(fscanf(arq, " %c", &c) != EOF)
    {
        if (c == 'a')
        {
            fscanf(arq, "%d", &num);
            armazena(f, num);
        }
        else if(c == 'r')
        {
            retira(f);
        }

        imprimindo_organizado(f);
    }

    fclose(arq);
    free(f);

    return 0;
}