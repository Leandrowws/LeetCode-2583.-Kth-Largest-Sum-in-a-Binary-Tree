#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

void SomaLevel(struct TreeNode* root, long long* vet, int nivel) {
    if(root!=NULL) {
        vet[nivel] += root->val;
        SomaLevel(root->left, vet, nivel + 1);
        SomaLevel(root->right, vet, nivel + 1);
    }
}

long long Altura(struct TreeNode* root) {
    if(root==NULL) {
        return -1;
    } else {
        int esq = Altura(root->left);
        int dir = Altura(root->right);
        if(esq > dir) {
            return 1 + esq;
        } else {
            return 1 + dir;
        }
    }
}

void Merge(long long vet[], long long inicio, int meio, long long fim) {
    long long i, j, k;
    long long n1 = meio - inicio + 1;
    long long n2 = fim - meio;

    long long *esq = (long long*)malloc(sizeof(long long) * n1);
    long long *dir = (long long*)malloc(sizeof(long long) * n2);

    for(i = 0; i < n1; i ++) {
        esq[i] = vet[inicio + i];
    }

    for(j = 0; j < n2; j++) {
        dir[j] = vet[meio + j + 1];
    }

    i = 0, j = 0, k = inicio;

    while(i < n1 && j < n2) {
        if(esq[i] <= dir[j]) {
            vet[k++] = esq[i++];
        } else {
            vet[k++] = dir[j++];
        }
    }

    while(i < n1) {
        vet[k++] = esq[i++];
    }

    while(j < n2) {
        vet[k++] = dir[j++];
    }

    free(esq);
    free(dir);
}

void MergeSort(long long vet[], int inicio, int fim) {
    if(inicio < fim) {
        long long meio = inicio + (fim - inicio) / 2;
        MergeSort(vet, inicio, meio);
        MergeSort(vet, meio+1, fim);
        Merge(vet, inicio, meio, fim);
    }
}

long long kthLargestLevelSum(struct TreeNode* root, int k) {
    if(root==NULL) {
        return -1;
    }
    int tam = Altura(root) + 1;
    long long *vet = (long long*)calloc(tam, sizeof(long long));

    SomaLevel(root, vet, 0);
    MergeSort(vet, 0, tam - 1);

    if(k > tam) {
        free(vet);
        return -1;
    }

    long long resposta = vet[tam - k];
    free(vet);
    return resposta;
}

struct TreeNode* Inserir(struct TreeNode* root, int val) {
    if(root==NULL) {
        struct TreeNode* aux = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        aux->val = val;
        aux->left = NULL;
        aux->right = NULL;
        return aux;
    } else {
        if(val < root->val) {
            root->left = Inserir(root->left, val);
        } else {
            root->right = Inserir(root->right, val);
        }
        return root;
    }
}

void Imprimir(struct TreeNode* root) {
    if(root!=NULL) {
        Imprimir(root->left);
        printf("%d ", root->val);
        Imprimir(root->right);
    }
}

int main() {
    struct TreeNode* arv = NULL;
    int k = 3;

    arv = Inserir(arv, 100);
    arv = Inserir(arv, 150);
    arv = Inserir(arv, 50);
    arv = Inserir(arv, 175);
    arv = Inserir(arv, 25);
    arv = Inserir(arv, 75);
    arv = Inserir(arv, 125);

    printf("Arvore: "); Imprimir(arv);

    printf("\n%d-esima maior soma dos niveis: %lld", k, kthLargestLevelSum(arv, 3));

    return 0;
}
