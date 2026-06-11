#include <stdlib.h>
#include <stdio.h>
#define NR_MAX 15 
#define W_MAX 100
#define max(a,b) (((a)>(b)?(a):(b)))
int obiecte[NR_MAX][2]={
  {0,0}, {15,4},{25,3},{12,5},{23,6}
};

int dp[NR_MAX][W_MAX]={0};

void dpR(int nr_ob,int greutate_max){
  for(int i = 1 ; i <= nr_ob;i++){
    for(int j = 1 ; j<=greutate_max;j++){
      if(obiecte[i][1] > j) dp[i][j]=dp[i-1][j]; //greutatea e mai mare decat cea 
        //pe care o putem baga in rucsac, deci e egal cu ceea ce era inainte (deci nu l luam)
      else{
        //daca putem sa l luam vom face maximul dintre profitul pe care aveam anterior si: 
        //FOARTE IMPORTANT, aici e TOT 
        //valoarea obiectului + valoarea de pe linia anterioara (adica ceea ce aveam deja), dar de pe coloana 
        //care are valoarea corespunzatoare greutatii ramase libere 
        //Deci daca cumva mai ramane greutatea de trei,atunci ne uitam la linia anterioara pe coloana trei si adunam la profit
        //Intuitiv: 
        //in formula mereu vom verifica daca mai exista ceva de adunat in cazul in care ramane greutate 
        dp[i][j]=max(dp[i-1][j],obiecte[i][0] +dp[i-1][j-obiecte[i][1]]);
      }
    }
  }
  printf("%d",dp[nr_ob][greutate_max]);
}

int main(){
  dpR(4,15);
  return 0;
}
