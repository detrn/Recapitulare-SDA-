#include <stdlib.h>
#include <stdio.h>
#define NR_MAX 15

int obiecte[NR_MAX][2]={
  {15,4},{25,3},{12,5},{23,6}
};
void swap(int* a,int* b){
  int aux = *a;
  *a=*b;
  *b=aux;
}
int partition(int l,int r){
 int i = l-1, pivot=obiecte[r][0]/obiecte[r][1];
  for(int j = l ; j < r  ;j++){
    if(obiecte[j][0]/obiecte[j][1] > pivot){
      i++;
      swap(&obiecte[j][0], &obiecte[i][0]);
      swap(&obiecte[j][1], &obiecte[i][1]);
    }
  }
  swap(&obiecte[i+1][0],&obiecte[r][0]);
  swap(&obiecte[i+1][1],&obiecte[r][1]);
  return i+1;
}
void quicksort(int l, int r){
  if(l<r){
    int p = partition(l,r);
    quicksort(l,p-1);
    quicksort(p+1,r);
  
  }
}
//important: se face o sortare oarecare pentru a avea raportul in ordine descrescatoare 
//adica sa fie pregatit pentru greedy 
//greedy va lua rapoartele de la index in sus astfel incat sa stim ce facem cu obiectele 
//la inceptu va fi 0, deci vom lua toate obiectele, apoi n - index (pentru ca primul a fost luat deja)
int nr_obiecte = 4, greutateMAX=15;
int greedy(int index, int greutateActuala, int profitActual){
  int profit_max= profitActual;
  for(int i = index ; i <nr_obiecte;i++){
    if(obiecte[i][1] + greutateActuala <=greutateMAX){
      profit_max+=obiecte[i][0];
      greutateActuala+=obiecte[i][1];
    }
  }
  return profit_max;
}
int best=-1;
//backtracking, doar ca inainte sa calculam ceva verificam daca upper boundul poate da o valoare mai buna decat cea 
//pe care o avem deja 
void branchAndBound(int nivel, int greutateActuala,int profitActual,int nr_obiecte){
  if(profitActual > best ){
    best = profitActual;
  }
  if(nivel ==nr_obiecte)
    return;
  int ub=greedy(nivel,greutateActuala,profitActual);
  if(best >= ub){
    return;
  }
  branchAndBound(nivel+1,greutateActuala,profitActual,nr_obiecte);
  if(greutateActuala + obiecte[nivel][1]<=greutateMAX){
    branchAndBound(nivel+1,greutateActuala + obiecte[nivel][1], profitActual +obiecte[nivel][0],nr_obiecte);
  }
}
int main(){
  quicksort(0,nr_obiecte-1);
  branchAndBound(0,0,0,4);
  printf("Profit maxim: %d",best);
  return 0;
}
