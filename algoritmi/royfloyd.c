#include <stdlib.h>
#include <stdio.h>
#define NR_MAX 15
#define min(a,b) (((a)<(b))?(a):(b))
#define INF 999
int graf[NR_MAX][NR_MAX]={
{0,3,4,99},
{3,0,4,2},
{99,4,0,5},
{5,2,5,0}
};

void roy_floyd(int n){
  for(int k = 0 ; k < n ; k++) 
    for(int i = 0 ; i < n ; i++)
      for(int j = 0 ; j < n ; j++)
        graf[i][j]=min(graf[i][k]+graf[k][j],graf[i][j]);
}
int main(){
  roy_floyd(4);
  int n =4;
  for(int i = 0 ; i < n ; i++){
    for(int j= 0; j< n ; j++)
      printf("%d ",graf[i][j]);
    printf("\n");
  }
  return 0;
}
