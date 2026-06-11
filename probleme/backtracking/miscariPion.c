//2.In cate moduri poate ajunge un pion de pe prima linie a unei table bidimensionale cu n linii si n coloane pe ultima linie a tablei.Se cunoaste coloana de plecare p.
//Pionul se poate deplasa numai pe o casuta alaturata si numai pe o linie mai mare.

#include <stdio.h>
#define NR_MAX 100

int miscari_x[3]={-1,0,1};
int tablou[NR_MAX][NR_MAX]={0};
void bk(int x, int y,int n){
  if(x ==n - 1){
    for(int i = 0 ; i < n ; i++){
      for(int j = 0 ; j < n ; j++){
        printf("%d ",tablou[i][j]);
      }
      printf("\n");
    }
    printf("--------------------------\n");
    return;
  }
  for(int i = 0; i<3;i++){
    int ny=y+miscari_x[i];
    int nx=x+1;
    if(ny >=0 && ny< n ){
      tablou[nx][ny]=1;
      bk(nx,ny,n);
      tablou[nx][ny]=0;
    }
  }
}


int main(){
  int n,c;
  scanf("%d %d",&n,&c);
  tablou[0][c-1]=1;
  bk(0,c-1,n);
  return 0;
}
