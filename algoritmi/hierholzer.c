#include <stdlib.h>
#include <stdio.h>
#define NR_MAX 15

int graf[5][5] = {
    {0,1,1,0,0},
    {1,0,1,0,0},
    {1,1,0,1,1},
    {0,0,1,0,1},
    {0,0,1,1,0}
};

void hierholzer(int n,int sursa){
  int stiva[NR_MAX], varf=0, ciclu[NR_MAX], varf_ciclu=0;
  stiva[varf++]=sursa;
  while(varf){
    int curent = stiva[varf-1];
    int gasit = 0 ; 
    for(int i = 0 ; i < n ; i++){
      if(graf[curent][i]){
        stiva[varf++]=i;
        graf[curent][i]=0;
        graf[i][curent]=0;
        gasit = 1 ;
        break;
      }
    }
    if(!gasit){
    ciclu[varf_ciclu++]=stiva[--varf];
    }
  }
  printf("Ciclu:\n");
  for(int i = 0 ; i < varf_ciclu;i++){
    printf("%d ",ciclu[i]);
  }
}
int main(){
  hierholzer(5,0);
  return 0;
}
