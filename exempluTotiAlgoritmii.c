#include <stdlib.h>
#include <stdio.h>
#define NODURI_DIJKSTRA 5
#define NODURI_FORD_FULKERSON 6
#define INF 999999
#define NODURI_PRIM 5
#define NODURI_HIERHOLZER 5

int graf_hierholzer[NODURI_HIERHOLZER][NODURI_HIERHOLZER] = {
    {0, 1, 1, 0, 0}, 
    {1, 0, 1, 1, 1}, 
    {1, 1, 0, 0, 0}, 
    {0, 1, 0, 0, 1}, 
    {0, 1, 0, 1, 0}  
};

int graf_prim[NODURI_PRIM][NODURI_PRIM] = {
    {0,   2,   INF, 6,   INF}, 
    {2,   0,   3,   8,   5},   
    {INF, 3,   0,   INF, 7},   
    {6,   8,   INF, 0,   9},   
    {INF, 5,   7,   9,   0}    
};
int graf_dijkstra[NODURI_DIJKSTRA][NODURI_DIJKSTRA] = {
    {0,   10,  INF, 5,   INF}, 
    {INF, 0,   1,   2,   INF},    
    {INF, INF, 0,   INF, 4},      
    {INF, 3,   9,   0,   2},
    {7,   INF, 6,   INF, 0}   };

int graf_ford_fulkerson[NODURI_FORD_FULKERSON][NODURI_FORD_FULKERSON] = {
    {0, 16, 13,  0,  0,  0}, 
    {0,  0, 10, 12,  0,  0}, 
    {0,  4,  0,  0, 14,  0}, 
    {0,  0,  9,  0,  0, 20}, 
    {0,  0,  0,  7,  0,  4}, 
    {0,  4,  5,  0,  8,  0}  };



void hierholzer(){
  int stiva[NODURI_HIERHOLZER*10],varf=0,ciclu[NODURI_HIERHOLZER*10],varfCiclu=0;
  int sursa = 0 ; 
  stiva[varf++]=sursa;
  while(varf){
    int curent = stiva[varf -1];
    int gasit = 0 ; 
    for(int i = 0 ; i < NODURI_HIERHOLZER; i++){
      if(graf_hierholzer[curent][i]){
        stiva[varf++]=i;
        gasit = 1 ;
        //important: NU UITA SA CONSUMI MUCHIILE CA SA NU MAI TREACA IAR PRIN ELE (LOGIC, NU?)
        graf_hierholzer[curent][i] = 0;
        graf_hierholzer[i][curent] = 0;
        break;
      }
    }
    if(!gasit){
      ciclu[varfCiclu++]=stiva[--varf];
    }
  }
  printf("Raspuns Hierholzer %d:\n",varfCiclu);
  for(int i = 0 ; i < varfCiclu; i++){
    printf("%d ", ciclu[i]);
  }
  printf("\n");
}
void prim(){
  int sursa = 0,cost=0; 
  int vizitat[NODURI_PRIM]={0}, parinte[NODURI_PRIM];
  for(int i = 0 ;  i< NODURI_PRIM; i++){
    parinte[i]=sursa;
  }
  vizitat[sursa]=1;
  parinte[sursa]=-1;
  for(int k = 0 ; k < NODURI_PRIM -1; k++){
    int min=999999,p=-1;
    for(int i = 0 ; i < NODURI_PRIM;i++){
      if(!vizitat[i] && graf_prim[i][parinte[i]]<min && graf_prim[i][parinte[i]]!=0){
        min=graf_prim[parinte[i]][i];
        p=i;
      }
    }
    if(p==-1) break;
    cost+=min;
    vizitat[p]=1;
    for(int i = 0 ; i < NODURI_PRIM;i++){
      if(!vizitat[i] && graf_prim[i][parinte[i]] > graf_prim[i][p])
        parinte[i]=p;
    }
  }
  printf("Raspuns Prim:\n");
  for(int i = 0 ; i < NODURI_PRIM; i++){  
    if(parinte[i]!=-1 && i!=sursa) 
    printf("%d %d\n",parinte[i],i);
  }
  printf("\nCost: %d\n",cost);
}
void dijkstra(){
  int vizitat[NODURI_DIJKSTRA]={0};
  int distante[NODURI_DIJKSTRA];
  int tata[NODURI_DIJKSTRA];
  for(int i = 0 ; i < NODURI_DIJKSTRA; i++ ){
    distante[i]=999999;
    tata[i]=-1;
  }
  int sursa=0;
  distante[sursa]=0;
  int destinatie=2;
  while(1){
    int curent=-1, min=999999;
    for(int i = 0 ; i < NODURI_DIJKSTRA; i++)
      if(!vizitat[i] && distante[i] < min){
        min=distante[i];
        curent=i;
      }
    if(curent == -1 ) break;
    vizitat[curent]=1;
    for(int i = 0 ; i < NODURI_DIJKSTRA; i++)
      if(!vizitat[i] && graf_dijkstra[curent][i]!=INF && distante[i] > distante[curent] + graf_dijkstra[curent][i]){
        distante[i]=distante[curent] +graf_dijkstra[curent][i];
        tata[i]=curent;
      }
  }
  printf("Raspuns Dijkstra:\n");
  for(int i = 0 ; i < NODURI_DIJKSTRA; i++){
    if(i!=sursa)
      printf("%d ", tata[i]);
  }
  printf("\n");
  printf("%d\n", distante[destinatie]);
  printf("\n"); 
}
void edmonds_karp(){
  int coada[NODURI_FORD_FULKERSON * 10], prim=0,ultim=0, vizitat[NODURI_FORD_FULKERSON];
  int parinte[NODURI_FORD_FULKERSON];
  int fluxMax=0; 
  int sursa = 0, drain = 5;
  while(1){
    for(int i = 0 ; i < NODURI_FORD_FULKERSON * 10; i++) coada[i]=0;
    for(int i = 0 ; i < NODURI_FORD_FULKERSON; i++){
      vizitat[i]=0;
      parinte[i]=-1;
    }
    prim=ultim=0;
    coada[ultim++]=sursa;
    vizitat[sursa]=1;
    while(prim < ultim){
      int curent = coada[prim++];
      for(int i = 0 ; i < NODURI_FORD_FULKERSON; i++){
        if(!vizitat[i] && graf_ford_fulkerson[curent][i]){
          coada[ultim++]=i;
          parinte[i]=curent;
          vizitat[i]=1;
        }
      }
    }
    if(!vizitat[drain]) break;
    int min=99999;
    for(int i = drain ; i!=sursa; i=parinte[i]){
      int j = parinte[i];
      if(graf_ford_fulkerson[j][i] < min) min = graf_ford_fulkerson[j][i];
    }
    for(int i=drain; i!=sursa; i=parinte[i]){
      int j = parinte[i];
      graf_ford_fulkerson[j][i]-=min;
      graf_ford_fulkerson[i][j]+=min;
    }
    fluxMax+=min;
  }
  printf("Raspuns edmonds_karp:\n");
  printf("%d",fluxMax);
}
void swap(int* a, int* b){
  int aux=*a; *a=*b; *b=aux;
}
int partition(int arr[],int l ,int r){
  int pivot = arr[r], i = l - 1;
  for(int j = l ; i < r -1 ;i++){
    if(arr[j] < pivot){
      i++;
      swap(&arr[i],&arr[j]);
    }
  }
  swap(&arr[i+1],&arr[r]);
  return i+1;
}
void quickSort(int arr[],int l, int r){
  if(l<r){
    int pivot = partition(arr,l,r);
    quickSort(arr,l,pivot);
    quickSort(arr,pivot+1,r);
  }
}
void kruskall(){
  printf("\nRaspuns Kruskall:\n");
  int parinte[NODURI_PRIM], nr_muchii=0, sursa=0,cost=0;
  for(int i = 0 ; i < NODURI_PRIM; i++){
    parinte[i]=i;
  }
  while(nr_muchii < NODURI_PRIM -1){
    int min=999999;
    int x=-1,y=-1;
    for(int i = 0 ; i < NODURI_PRIM; i++)
      for(int j = 0 ; j < NODURI_PRIM; j++){
        if(graf_prim[i][j] < min && graf_prim[i][j] && graf_prim[i][j]!=INF &&parinte[i]!=parinte[j]){
          min=graf_prim[i][j];
          x=i;
          y=j;
        }
      }
    if(x==-1) break;
    cost+=graf_prim[x][y];
    nr_muchii++;
    printf("%d %d",x,y);
    int cy=parinte[y];
    printf("\n");
    for(int i = 0 ; i < NODURI_PRIM; i++)
      if(parinte[i] == cy)
        parinte[i]=parinte[x];
  }
 printf("Cost Kruskall:%d",cost);
}
int main(){
  hierholzer();
  prim();
  dijkstra();
  edmonds_karp();
  kruskall();
  return 0;
}
