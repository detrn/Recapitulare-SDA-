//6.Sa se decompuna un numar in suma de numere prime. Generati toate solutiile
#include <stdio.h>
#define N_MAX 10000

int prime[N_MAX]={0};
int valorile_prime[N_MAX];
int sol[N_MAX]={0};
void ciur(int n){
  for(int i  = 2 ; i < n ; i++ )
    prime[i]=1;
  for(int i =2; i*i <= n ;i++){
    if(prime[i]){
      for(int j = i*i ; j<=n ; j+=i)
        prime[j]=0;
    }
  }
  int j = 0;
  for(int i = 0 ; i < n ; i++)
    if(prime[i]){
      valorile_prime[j]=i;
      j++;
    }
}

void bk(int sum, int pos, int n,int start){
  if(sum == n){
    for(int i = 0 ; i < pos ; i++){
      printf("%d ", sol[i]);
    }
    printf("\n");
    return;
  }
  for(int i = start ; valorile_prime[i]!=0; i++){
    if(sum + valorile_prime[i] <= n){
      sol[pos]=valorile_prime[i];
      bk(sum+valorile_prime[i],pos+1,n,i);
      }
  }
}

int main(){
  int n; 
  scanf("%d", &n);
  ciur(n);
  bk(0,0,n,1);
  return 0;

}
