#include <iostream>
#include <cstdlib>
using namespace std;

struct Nod {
    int valoare;
    Nod* stanga;
    Nod* dreapta;
};

struct Heap {
    Nod* radacina;
    int marime;
};

Nod* creeazaNod(int valoare) {
    Nod* n = (Nod*)malloc(sizeof(Nod));
    n->valoare = valoare;
    n->stanga = n->dreapta = nullptr;
    return n;
}

void schimba(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(Nod* n) {
    if (!n) return;
    Nod* celMaiMare = n;
    if (n->stanga && n->stanga->valoare > celMaiMare->valoare)
        celMaiMare = n->stanga;
    if (n->dreapta && n->dreapta->valoare > celMaiMare->valoare)
        celMaiMare = n->dreapta;
    if (celMaiMare != n) {
        schimba(&n->valoare, &celMaiMare->valoare);
        heapify(celMaiMare);
    }
}

void adauga(Nod** radacina, int valoare) {
    if (!(*radacina)) {
        *radacina = creeazaNod(valoare);
        return;
    }
    if (!(*radacina)->stanga) adauga(&((*radacina)->stanga), valoare);
    else if (!(*radacina)->dreapta) adauga(&((*radacina)->dreapta), valoare);
    else adauga(&((*radacina)->stanga), valoare);
    heapify(*radacina);
}

Nod* gasesteUltimul(Nod* radacina) {
    if (!radacina) return nullptr;
    if (!radacina->stanga && !radacina->dreapta) return radacina;
    if (!radacina->dreapta) return radacina->stanga;
    Nod* ultimStanga = gasesteUltimul(radacina->stanga);
    Nod* ultimDreapta = gasesteUltimul(radacina->dreapta);
    return ultimDreapta ? ultimDreapta : ultimStanga;
}

void stergeRadacina(Nod** radacina) {
    if (!(*radacina)) return;
    Nod* ultim = gasesteUltimul(*radacina);
    if (ultim == *radacina) {
        free(*radacina);
        *radacina = nullptr;
        return;
    }
    (*radacina)->valoare = ultim->valoare;
    free(ultim);
    heapify(*radacina);
}

void actualizeaza(Nod* radacina, int vecheValoare, int nouaValoare) {
    if (!radacina) return;
    if (radacina->valoare == vecheValoare) radacina->valoare = nouaValoare;
    actualizeaza(radacina->stanga, vecheValoare, nouaValoare);
    actualizeaza(radacina->dreapta, vecheValoare, nouaValoare);
    heapify(radacina);
}

void afiseazaHeap(Nod* radacina) {
    if (!radacina) return;
    cout << radacina->valoare << " ";
    afiseazaHeap(radacina->stanga);
    afiseazaHeap(radacina->dreapta);
}

void heapifyMin(int v[], int n, int i) {
    int celMaiMic = i;
    int stanga = 2 * i + 1;
    int dreapta = 2 * i + 2;

    if (stanga < n && v[stanga] < v[celMaiMic])
        celMaiMic = stanga;
    if (dreapta < n && v[dreapta] < v[celMaiMic])
        celMaiMic = dreapta;
    if (celMaiMic != i) {
        schimba(&v[i], &v[celMaiMic]);
        heapifyMin(v, n, celMaiMic);
    }
}

void construiesteMinHeap(int v[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapifyMin(v, n, i);
}

void heapsortMin(int v[], int n) {
    construiesteMinHeap(v, n);
    for (int i = 0; i < n; i++) {
        cout << v[0] << " ";
        v[0] = v[n - i - 1];
        heapifyMin(v, n - i - 1, 0);
    }
    cout << "\n";
}

int main() {
    Heap h;
    h.radacina = nullptr;
    h.marime = 0;

    adauga(&h.radacina, 10);
    adauga(&h.radacina, 20);
    adauga(&h.radacina, 5);
    adauga(&h.radacina, 30);

    afiseazaHeap(h.radacina);
    cout << "\n";

    stergeRadacina(&h.radacina);
    afiseazaHeap(h.radacina);
    cout << "\n";

    actualizeaza(h.radacina, 20, 50);
    afiseazaHeap(h.radacina);
    cout << "\n";

    int vector[] = {10, 20, 5, 30, 15, 40};
    int n = sizeof(vector) / sizeof(vector[0]);
    heapsortMin(vector, n);

    return 0;
}