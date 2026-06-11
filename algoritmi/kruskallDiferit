#include <stdlib.h>
#include <stdio.h>
#define INF 9999
#define NR_MAX 15 
typedef struct muchie{
  int x,y, cost;
}muchie; 

void swap(muchie* a, muchie* b){
  muchie aux; 
  aux = *a;
  *a=*b;
  *b=aux;
}
int graf[NR_MAX][NR_MAX] = {
    {0,   3,  INF,  1,  INF, INF},
    {3,   0,   1,   3,  INF, INF},
   {INF,  1,   0,   1,   5,   4 },
    {1,   3,   1,   0,   6,  INF},
   {INF, INF,  5,   6,   0,   2 },
   {INF, INF,  4,  INF,  2,   0 }
};
muchie muchii[NR_MAX*NR_MAX];
int k = 0 ;
void faMuchii(int n){ 
  for(int i = 0 ; i < n ; i ++)
    for(int j = 0 ; j  <n ; j++)
      if(graf[i][j]!=INF && graf[i][j]){
        muchie aux;
        aux.x=i;aux.y=j;aux.cost=graf[i][j];
        muchii[k++] = aux; 
      }
}
void sorteazaMuchii(){
  int i = 0 ; 
  while(i  < k){
    int j = i ;
    while(j > 0){
      if(muchii[j].cost > muchii[j+1].cost )
        swap(&muchii[j],&muchii[j+1]);
      j--;
    }
    i++;
  }
}
int reprezentant[NR_MAX];
void init(int n){
  for(int i = 0 ; i < n ; i++){
    reprezentant[i]=i;
  }
}
//ramane implementarea normala ca si pana acum 
//deci sortam toate cele 
//apoi implementarea propriu zisa: 
//fiecare are parintele propriu 
//gasim muchii, verificam daca au reprezentanti diferiti 
//folosim nodurile din capetele muchiilor pentru asta (adica x si y pt fiecare muchie)
//daca au reprezentanti diferiti atunci putem sa afisam muchia 
//adaugam costul 
//foarte important: actualizam reprezentantii: 
//acum toate nodurile ce au ca reprezentant (exemplu reprezentantul lui 1, caci muchia ar uni 
//1 cu 2) vor avea ca reprezentat 2 (se face cu for, totul simplu)
//repetam pana avem n-1 muchii sau i < k , unde k e numarul de muchii 
//chiar foarte usor de facut odata ce retii structura
void kruskall(int n,int sursa){
  faMuchii(n);
  sorteazaMuchii();
  init(n);
  int muchiiPuse=0;
  int cost_total=0;
  for(int i = 0 ; i < k && muchiiPuse < n-1; i++){
    int x = muchii[i].x;
    int y = muchii[i].y;
    int rx = reprezentant[x];
    int ry=reprezentant[y];
    if(rx!=ry){
      printf("%d %d\n",x,y);
      cost_total+=muchii[i].cost;
      muchiiPuse++;
      for(int j = 0; j < n ; j++){
        if(reprezentant[j]==rx){
          reprezentant[j]=ry;
        }
      }
    }
  }
  printf("%d\n",cost_total);
}
int main(){
  kruskall(6,0);
}
