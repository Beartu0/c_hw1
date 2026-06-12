#include <stdio.h>
#include <string.h>

#define MAX_SATIR 1000
#define MAX_UZUN 1000

void enterSil(char yazi[]) {
    int n = strlen(yazi);
    if (n > 0 && yazi[n - 1] == '\n') {
        yazi[n - 1] = '\0';
    }
}

int oku(char dosya[], char satirlar[][MAX_UZUN]) {
    FILE *f = fopen(dosya, "r");
    int adet = 0;

    if (f == NULL) {
        printf("File could not be opened.\n");
        return 0;
    }

    while (adet < MAX_SATIR && fgets(satirlar[adet], MAX_UZUN, f) != NULL) {
        adet++;
    }

    fclose(f);
    return adet;
}

void yaz(char dosya[], char satirlar[][MAX_UZUN], int adet) {
    FILE *f = fopen(dosya, "w");
    int i;

    for (i = 0; i < adet; i++) {
        fputs(satirlar[i], f);
    }

    fclose(f);
}

void print(char dosya[]) {
    char satirlar[MAX_SATIR][MAX_UZUN];
    int adet = oku(dosya, satirlar);
    int i;

    for (i = 0; i < adet; i++) {
        printf("%s", satirlar[i]);
    }
}

void search(char dosya[]) {
    char satirlar[MAX_SATIR][MAX_UZUN];
    char aranan[MAX_UZUN];
    char *yer;
    int adet = oku(dosya, satirlar);
    int sayac = 0;
    int i, bulundu;

    printf("Search term: ");
    fgets(aranan, MAX_UZUN, stdin);
    enterSil(aranan);

    printf("Line numbers: ");
    for (i = 0; i < adet; i++) {
        bulundu = 0;
        yer = satirlar[i];

        while ((yer = strstr(yer, aranan)) != NULL) {
            sayac++;
            bulundu = 1;
            yer++;
        }

        if (bulundu) {
            printf("%d ", i + 1);
        }
    }

    printf("\nOccurrences: %d\n", sayac);
}

void replace(char dosya[]) {
    char satirlar[MAX_SATIR][MAX_UZUN];
    char aranan[100], yeni[100], sonuc[MAX_UZUN];
    int j, k, aUzun, yUzun;
    int adet = oku(dosya, satirlar);
    int i;

    printf("Search word: ");
    fgets(aranan, 100, stdin);
    enterSil(aranan);
    if (strlen(aranan) == 0) return;

    printf("Replacement word: ");
    fgets(yeni, 100, stdin);
    enterSil(yeni);

    aUzun = strlen(aranan);
    yUzun = strlen(yeni);

    for (i = 0; i < adet; i++) {
        j = 0;
        k = 0;

        while (satirlar[i][j] != '\0') {
            if (strncmp(&satirlar[i][j], aranan, aUzun) == 0) {
                strcpy(&sonuc[k], yeni);
                k += yUzun;
                j += aUzun;
            } else {
                sonuc[k] = satirlar[i][j];
                k++;
                j++;
            }
        }

        sonuc[k] = '\0';
        strcpy(satirlar[i], sonuc);
    }

    yaz(dosya, satirlar, adet);
    printf("File saved.\n");
}

void insert(char dosya[]) {
    char satirlar[MAX_SATIR][MAX_UZUN];
    char cumle[MAX_UZUN];
    int adet = oku(dosya, satirlar);
    int no, i;

    printf("Line number: ");
    scanf("%d", &no);
    getchar();

    printf("Sentence: ");
    fgets(cumle, MAX_UZUN, stdin);
    enterSil(cumle);

    for (i = adet; i >= no; i--) {
        strcpy(satirlar[i], satirlar[i - 1]);
    }

    sprintf(satirlar[no - 1], "%s\n", cumle);
    yaz(dosya, satirlar, adet + 1);
    printf("File saved.\n");
}

int main(int argc, char *argv[]) {
    int sec;

    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    do {
        printf("\n1. Print\n");
        printf("2. Search\n");
        printf("3. Replace\n");
        printf("4. Insert\n");
        printf("5. Exit\n");
        printf("Choice: ");
        scanf("%d", &sec);
        getchar();

        if (sec == 1) print(argv[1]);
        else if (sec == 2) search(argv[1]);
        else if (sec == 3) replace(argv[1]);
        else if (sec == 4) insert(argv[1]);
    } while (sec != 5);

    return 0;
}
