#include <stdlib.h>
#include <stdio.h>
#define MAX_NOD 15 
#define INF 999

int graf[MAX_NOD][MAX_NOD] = {
    {0, 4, 2, 0, 0, 0},
    {4, 0, 5, 10, 0, 0},
    {2, 5, 0, 0, 3, 0},
    {0, 10, 0, 0, 4, 11},
    {0, 0, 3, 4, 0, 8},
    {0, 0, 0, 11, 8, 0}
};

int vizitat[MAX_NOD];
int parinte[MAX_NOD];
int distanta[MAX_NOD];

int nodApropiat(int n){
  int mini=9999, index=-1;
  for(int i = 0 ; i < n ; i ++)
    if(!vizitat[i] && distanta[i] < mini){
      mini=distanta[i];
      index=i;
    }
  return index;
}

void init(int n){
  for(int i = 0 ; i < n; i++){
    vizitat[i]=0;
    parinte[i]=-1;
    distanta[i]=INF;
  }
}

void dijkstra(int sursa,int destinatie,int n){
  init(n);
  distanta[sursa]=0;
  while(1){
    int curent = nodApropiat(n);
    if(curent == -1 ) break;
    vizitat[curent]=1;
    for(int i = 0 ; i < n ; i++){
      if(graf[curent][i] && !vizitat[i]){
        if(distanta[i] > distanta[curent] +graf[curent][i]){
          distanta[i]=distanta[curent]+graf[curent][i];
          parinte[i]=curent;
        }
      }
    }
  }
  printf("Drum:\n");
  printf("%d ",sursa);
  for(int i=destinatie; i !=sursa && parinte[i]!=-1; i = parinte[i]){
    printf("%d ",i);
  }
  printf("\nDistanta de la sursa la destinatie:\n%d",distanta[destinatie]);

}
int main(){
  dijkstra(0,3,6);
  return 0;
}
