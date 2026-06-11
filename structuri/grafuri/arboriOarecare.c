#include <stdlib.h>
#include <stdio.h>

//teapa fraiere ca nu e chiar asa la arborii oarecare 
//se modifica destul de mult of asa ceva 

typedef struct nod{
  int val;
  struct nod* fiu,*frate; //primul plod si primul frate (pentru parcurgere, evident)
}nod; 

nod* root = NULL; 
int gasit = 0;
int tata, val_fiu; //pe astea le punem globale, caci le folosim in ambele functii 
//insereaza e de fapt o cautare 
//adica noi primim radacina (adica nod)
//noi primim valoarea tata si o cautam recursiv in arbore ca sa stim daca exista 
//cand gasim tatal facem relatia 
void insereaza(nod* curent){
  if(!curent || gasit) return; //verificam daca am gasit nodul deja ca sa nu mai verificam degeaba cand revenim pe stiva 
  if(curent->val == tata){
    nod* copil = malloc(sizeof(nod)); //init copil 
    copil->val = val_fiu; //mutam valoarea in copil 
    copil->frate = curent->copil; //cream legatura copil frate = nod copil (inainte de a l face pe acesta copil, adica ultimul copil pe
    //pe care l avea nod)
    curent->fiu = copil; //abia acum spunem ca copil va fi copilul nodului
    copil->fiu = NULL; //asta putem s o facem cand vrem noi ca n are relevanta
    gasit =1;
  }
  else{
    insereaza(curent->fiu);
    insereaza(curent->frate);
  }
  
}


//asta e a doua functie, caci aici folosim o functie de inserare 
//cam contraintuitiv totul predat aici, dar ce sa i faci 
nod* construiesteArboreOarecare(){
  nod* radacina = malloc(sizeof(nod));
  printf("Valoarea radacinii:\n");
  scanf("%d",&radacina->val); //aici am citit radacina 

  radacina->fiu=radacina->frate=NULL;
  printf("Valorile tatalui si al fiului:\n");
  while(scanf("%d %d",&tata,&val_fiu) == 2){
    gasit = 0 ; 
    insereaza(radacina); //acum avem valorile citite astfel incat sa putem insera 
  }
}
void stergeNod(nod* root){
  nod* parinte=NULL, *ultimul=NULL;
  //parcurgere cu bfs aparent 
  nod* coada[100]; int prim=0, ultim=0;
  coada[ultim++]=root; //punem primul nod in coada
  while(prim < ultim){ //conditia clasica de coada 
    nod* curent = coada[prim++]; //parcurgere bfs 
    if(curent->st){ //daca exista 
      parinte=curent; 
      coada[ultim++]=curent->st;
    }
    if(curent->dr){
      parinte=curent;
      coada[ultim++]=curent->dr;
    }
    ultimul =curent; //abia aici ultimul devine curent
//pasi mentali:
    //pornim din radacina: daca radacina are fiu stang il punem in coada, daca ar fiu drept il punem si pe el 
    //important: pointerul parinte o sa pointeze spre curent doar daca curent are copii (ca altfel parinte ar fi pointat spre ultimul)
    //la final ultim devine curent (desi nu cred ca ar fi fost o problema ca ultim sa devina curent de la inceput, dar mna)
    //ca sa mentinem arborele binar complet trebuie sa verificam care din copiii parintelui este egal cu ultimul
    //se face comparatie si evident acel copil va fi sters 
    //nu uita sa eliberezi ultimul 
  }
  if(parinte->st == ultimul) 
    parinte->st=NULL;
  else if(parinte->dr==ultimul) parinte->dr=NULL;
  free(ultimul);
  }
//varf,subarbori fii 
void preordine(nod* curent){
  if(!curent) return;
  else{
    printf("%d ",curent->val);
    preordine(curent->fiu);
    preordine(curent->frate);
  }
}
//subarbori fii, parinte 
//2  5  6  3  9  10  11  7  8  4  1
void apostordine(nod* curent){
  if(!curent) return;
  else{
    nod* y;
    y=curent->fiu;
    while(y){
      apostordine(y);
       y=y->frate;
    }
    printf("%d "curent->val) 
  }
}
int main(){
  nod* arbore=construiesteArboreOarecare();
  return 0;
}
//important: la ambii arbori se construieste recursiv structura 
//la cei binari completi e mai usor, ca doar mergem la stanga si la dreapta cum ne trebuie 
//la bst e important de memorat ca se apeleaza de n ori inafara constructiei initiale 

void merge(int arr,int l,int r, int mij){
  int n1=m-l+1; int n2=r-m;
  int tab1[n1],tab2[n2];
  for(int i = 0; i<n1;i++){
    tab1[i]=arr[i +l];
  }
  for(int i = 0; i<n2;i++)
    tab2[i]=arr[m+1+j];
  int k = l,i=0,j=0;
  while(i<n1 && j<n2)
    if(tab1[i] < tab2[i]){
      i++
      arr[k++]=tab1[i];
    }
    else{
      j++;
      arr[k++]=tab2[i];
    }
  }
void mergeSort(int arr[],int l,int r){
  if(l<r){
  int mij = (l+r)/2;
  mergeSort(arr,l,m);
  mergeSort(arr,m+1,r);
  merge(arr,l,m,r);
  }
}
  while(i<n1){
    arr[k++]=tab1[i];
    p++;
  }
  while(j<n2){
    arr[k++]=tab2[i];
    q++;
  }
}


void bubbleSort(){
  for(int i = 0 ; i < n -1 ; i++)
    for(int j = 0 ; j < n - i ; j++)
      if(a[j]> arr[j+1]) swap(&a[j],&a[j+1]);
}

void inserionSort(){
  int i = 0 ; 
  while (i < n ){
    int j = i; 
    while ( j > 0 ){
      if(a[j+1] > a[j])
        swap(&a[j-1],&a[j]);
      j--;
    }
    i++;
  }
}
