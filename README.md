# Recapitulare-SDA

Conține aproximativ toată materia necesară promovării la examenul de Structuri de Date și Algoritmi din cadrul Universității „Dunărea de Jos" din Galați.

În repo pot fi găsite algoritmii fundamentali implementați, probleme rezolvate și teme de laborator.

## Cerințe

- `gcc` — pentru fișiere `.c`
- `g++` — pentru fișiere `.cpp`

## Rulare

**C:**
```bash
gcc nume_fisier.c -o output
./output
```

**C++:**
```bash
g++ nume_fisier.cpp -o output
./output
```

**Exemplu:**
```bash
gcc algoritmi/dijkstra.c -o dijkstra
./dijkstra
```

## Structură

```
algoritmi/      — implementări algoritmi clasici (Dijkstra, Prim, Kruskal etc.)
probleme/       — probleme rezolvate grupate pe tehnică
structuri/      — structuri de date (grafuri, heap, stivă, coadă)
sortari/        — algoritmi de sortare
```
