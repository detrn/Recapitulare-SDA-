//Pasul 1: 
//folosim bfs pentru a construi drum
//de la sursa la drain 
//asta face bfsul care trebuie sa returneze 1 sau 0 si sa modifice tabloul 
//parinte si vizitat (vizitat si parinte se reseteaza la fiecare apel) --bfs e iterativ d aia 

//Pasul 2:
//reconstruim drumul si l parcurgem pentru a gasi bottleneckul 

//Pasul 3: 
//Parcurgem iar drumul si modificam matricea 

//Asta i tot 

#include <stdlib.h>
#include <stdio.h>
#define min(a,b) (((a)<(b))?(a):(b))
#define NODURI_MAX 1000
parinte[NODURI_MAX];
int bsf(int sursa, int drain, int n){
  int vizitat[n]={0};
  int coada[n], prim=0, ultim=0;
  coada[ultim++]=sursa;
  parinte[sursa]=-1;
  vizitat[sursa]=1;
  while(prim < ultim){
    int curent = coada[prim++];
    for(int i = 0 ; i < n ; i++){
      if(graf[curent][i] &&!vizitat[i]){
        vizitat[i]=1;
        parinte[i]=curent;
        coada[ultim++]=i;
      }
    }
  }
  return vizitat[drain];
}

void edmondsKarp(int sursa, int drain, int n){
  int flow_max=0;
  while(bsf(sursa,drain,n)){
    int mini = 9999;
    for(int i = drain; i!=sursa; i=parinte[i] ){
      int j = parinte[i];
      mini=min(mini,graf[j][i]);
    }
    for(int i = drain; i!=sursa; i=parinte[i]){
      int j = parinte[i];
      graf[j][i]-=mini;
      graf[i][j]+=mini;
    }
    flow_max+=mini;
  }
  printf("%d",flow_max);
}

int main(){

}
