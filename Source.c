#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Cvor {
    int broj;
    int prioritet;
    struct Cvor* sljedeci;
} Cvor;

Cvor* vrh = NULL;
Cvor* pocetak = NULL;
int brojElemenata = 0;
int maksimum;

void ispisStoga() {
    if (vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* pomocni = vrh;

    printf("Stog: ");

    do {
        printf("%d ", pomocni->broj);
        pomocni = pomocni->sljedeci;
    } while (pomocni != vrh);

    printf("\n");
}

void push() {
    if (brojElemenata == maksimum) {
        printf("Stog je pun!\n");
        ispisStoga();
        return;
    }

    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->broj = rand() % 91 + 10;

    if (vrh == NULL) {
        vrh = novi;
        novi->sljedeci = novi;
    }
    else {
        Cvor* zadnji = vrh;

        while (zadnji->sljedeci != vrh) {
            zadnji = zadnji->sljedeci;
        }

        novi->sljedeci = vrh;
        zadnji->sljedeci = novi;
        vrh = novi;
    }

    brojElemenata++;

    printf("Dodano: %d\n", novi->broj);
    ispisStoga();
}

void pop() {
    if (vrh == NULL) {
        printf("Stog je prazan!\n");
        ispisStoga();
        return;
    }

    Cvor* pomocni = vrh;

    if (vrh->sljedeci == vrh) {
        vrh = NULL;
    }
    else {
        Cvor* zadnji = vrh;

        while (zadnji->sljedeci != vrh) {
            zadnji = zadnji->sljedeci;
        }

        vrh = vrh->sljedeci;
        zadnji->sljedeci = vrh;
    }

    printf("Uklonjeno: %d\n", pomocni->broj);

    free(pomocni);
    brojElemenata--;

    ispisStoga();
}

void ispisReda() {
    if (pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    Cvor* pomocni = pocetak;

    printf("Red s prioritetom:\n");

    while (pomocni != NULL) {
        printf("Broj: %d | Prioritet: %d\n",
            pomocni->broj, pomocni->prioritet);

        pomocni = pomocni->sljedeci;
    }
}

void enqueue() {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->broj = rand() % 91 + 10;
    novi->prioritet = rand() % 5 + 1;
    novi->sljedeci = NULL;

    if (pocetak == NULL ||
        novi->prioritet > pocetak->prioritet) {

        novi->sljedeci = pocetak;
        pocetak = novi;
    }
    else {
        Cvor* pomocni = pocetak;

        while (pomocni->sljedeci != NULL &&
            pomocni->sljedeci->prioritet >= novi->prioritet) {

            pomocni = pomocni->sljedeci;
        }

        novi->sljedeci = pomocni->sljedeci;
        pomocni->sljedeci = novi;
    }

    printf("Dodano: %d | Prioritet: %d\n",
        novi->broj, novi->prioritet);

    ispisReda();
}

void dequeue() {
    if (pocetak == NULL) {
        printf("Red je prazan!\n");
        ispisReda();
        return;
    }

    Cvor* pomocni = pocetak;

    printf("Uklonjeno: %d | Prioritet: %d\n",
        pomocni->broj, pomocni->prioritet);

    pocetak = pocetak->sljedeci;

    free(pomocni);

    ispisReda();
}

int main() {
    srand((unsigned)time(NULL));

    int izbor;
    int operacija;

    printf("Odaberi strukturu podataka:\n");
    printf("1 - Cirkularni stog\n");
    printf("2 - Red s prioritetom\n");
    printf("Odabir: ");
    scanf_s("%d", &izbor);

    if (izbor == 1) {
        printf("Unesi maksimalan broj elemenata stoga: ");
        scanf_s("%d", &maksimum);

        if (maksimum <= 0) {
            printf("Maksimalan broj mora biti veci od 0!\n");
            return 0;
        }

        do {
            printf("\n--- CIRKULARNI STOG ---\n");
            printf("1 - Push\n");
            printf("2 - Pop\n");
            printf("3 - Ispis\n");
            printf("0 - Izlaz\n");
            printf("Odabir: ");
            scanf_s("%d", &operacija);

            switch (operacija) {
            case 1:
                push();
                break;
            case 2:
                pop();
                break;
            case 3:
                ispisStoga();
                break;
            case 0:
                printf("Kraj programa.\n");
                break;
            default:
                printf("Pogresan odabir!\n");
            }

        } while (operacija != 0);

        while (vrh != NULL) {
            pop();
        }
    }
    else if (izbor == 2) {
        do {
            printf("\n--- RED S PRIORITETOM ---\n");
            printf("1 - Enqueue\n");
            printf("2 - Dequeue\n");
            printf("3 - Ispis\n");
            printf("0 - Izlaz\n");
            printf("Odabir: ");
            scanf_s("%d", &operacija);

            switch (operacija) {
            case 1:
                enqueue();
                break;
            case 2:
                dequeue();
                break;
            case 3:
                ispisReda();
                break;
            case 0:
                printf("Kraj programa.\n");
                break;
            default:
                printf("Pogresan odabir!\n");
            }

        } while (operacija != 0);

        while (pocetak != NULL) {
            dequeue();
        }
    }
    else {
        printf("Pogresan odabir!\n");
    }

    return 0;
}
