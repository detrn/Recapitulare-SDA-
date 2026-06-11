//Se consideră un șir cu n elemente, numere naturale. Folosind metoda Divide et Impera,
//determinați suma elementelor pare din acest șir.

#include <stdio.h>

int div(int arr[],int nr, int st ,int dr){
  if(st == dr){
    if(arr[st]%2==0) return arr[st];
    else return 0;
  }
  int middle=(st+dr)/2;
  return div(arr,nr,st,middle) + div(arr,nr,middle+1,dr);
}

int main(){
  int n, arr[10000]={0};
  scanf("%d",&n);
  for(int i = 0; i < n ; i++)
    scanf("%d",&arr[i]);
  int ok=div(arr,n,0,n-1);
  printf("%d \n", ok);
  return 0;
}
