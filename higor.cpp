#include <stdio.h>
#include <stdlib.h>

void bubbleSort(int *v, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (v[j] > v[j + 1]) {
                int aux = v[j]; v[j] = v[j + 1]; v[j + 1] = aux;
            }
}

void insertionSort(int *v, int n) {
    for (int i = 1; i < n; i++) {
        int chave = v[i], j = i - 1;
        while (j >= 0 && v[j] > chave) v[j + 1] = v[j--];
        v[j + 1] = chave;
    }
}

void selectionSort(int *v, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (v[j] < v[min]) min = j;
        int aux = v[i]; v[i] = v[min]; v[min] = aux;
    }
}

void merge(int *v, int ini, int meio, int fim) {
    int i = ini, j = meio + 1, k = 0;
    int *aux = malloc((fim - ini + 1) * sizeof(int));
    while (i <= meio && j <= fim) aux[k++] = (v[i] <= v[j]) ? v[i++] : v[j++];
    while (i <= meio) aux[k++] = v[i++];
    while (j <= fim) aux[k++] = v[j++];
    for (i = ini, k = 0; i <= fim; i++, k++) v[i] = aux[k];
    free(aux);
}

void mergeSort(int *v, int ini, int fim) {
    if (ini < fim) {
        int meio = (ini + fim) / 2;
        mergeSort(v, ini, meio);
        mergeSort(v, meio + 1, fim);
        merge(v, ini, meio, fim);
    }
}

void quickSort(int *v, int ini, int fim) {
    int i = ini, j = fim, pivo = v[(ini + fim) / 2];
    while (i <= j) {
        while (v[i] < pivo) i++;
        while (v[j] > pivo) j--;
        if (i <= j) { int aux = v[i]; v[i++] = v[j]; v[j--] = aux; }
    }
    if (ini < j) quickSort(v, ini, j);
    if (i < fim) quickSort(v, i, fim);
}


int lerArquivo(const char *nome, int *v) {
    FILE *fp = fopen(nome, "r");
    if (!fp) return 0;
    int n = 0;
    while (fscanf(fp, "%d", &v[n]) != EOF) n++;
    fclose(fp);
    return n;
}

void salvarArquivo(const char *nome, int *v, int n) {
    FILE *fp = fopen(nome, "w");
    if (!fp) return;
    for (int i = 0; i < n; i++) fprintf(fp, "%d\n", v[i]);
    fclose(fp);
}

void criarArquivo(const char *nome) {
    FILE *fp = fopen(nome, "w");
    if (!fp) return;
    int n, valor;
    printf("Quantos numeros deseja gravar? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Digite o numero %d: ", i + 1);
        scanf("%d", &valor);
        fprintf(fp, "%d\n", valor);
    }
    fclose(fp);
}

void exibirArquivo(const char *nome) {
    FILE *fp = fopen(nome, "r");
    if (!fp) return;
    int x; printf("\nConteudo de '%s': ", nome);
    while (fscanf(fp, "%d", &x) != EOF) printf("%d ", x);
    printf("\n"); fclose(fp);
}

void alterarValor(const char *nome) {
    int v[100], n = lerArquivo(nome, v);
    if (n == 0) return;
    int pos, novo;
    printf("Posicao (1-%d): ", n); scanf("%d", &pos);
    if (pos < 1 || pos > n) return;
    printf("Novo valor: "); scanf("%d", &novo);
    v[pos - 1] = novo;
    salvarArquivo(nome, v, n);
}

int main() {
    int op, n, v[100];
    const char *arq = "dados.txt", *ord = "ordenado.txt";
    do {
        printf("\n===== MENU =====\n"
               "1 - Criar arquivo\n2 - Exibir arquivo\n3 - Ordenar\n4 - Alterar e reordenar\n0 - Sair\nEscolha: ");
        scanf("%d", &op);

        if (op == 1) criarArquivo(arq);
        else if (op == 2) exibirArquivo(arq);
        else if (op == 3) {
            n = lerArquivo(arq, v);
            if (!n) continue;
            printf("\nMetodo (1-Bubble 2-Insertion 3-Selection 4-Merge 5-Quick): ");
            int m; scanf("%d", &m);
            switch (m) {
                case 1: bubbleSort(v, n); break;
                case 2: insertionSort(v, n); break;
                case 3: selectionSort(v, n); break;
                case 4: mergeSort(v, 0, n - 1); break;
                case 5: quickSort(v, 0, n - 1); break;
                default: continue;
            }
            salvarArquivo(ord, v, n);
            printf("Ordenado: "); for (int i = 0; i < n; i++) printf("%d ", v[i]); printf("\n");
        }
        else if (op == 4) {
            alterarValor(arq);
            n = lerArquivo(arq, v);
            quickSort(v, 0, n - 1);
            salvarArquivo(ord, v, n);
        }
    } while (op != 0);

    return 0;
}
