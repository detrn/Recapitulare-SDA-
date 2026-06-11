#include <iostream>
#include <cstring>
using namespace std;

const int NR_CHAR=250;
char sir[NR_CHAR]={};
int mini=9999;

void citesteSir(char* x,const int y) {
    cin.get(x,y);
}
int numarCuvinte(char* x) {
    char copie[NR_CHAR];
    strcpy(copie,x);
    char* token=copie;
    token=strtok(copie," ");
    int nr=0;
    while (token!=nullptr) {
        nr++;
        if (strlen(token)<mini) mini=(int)strlen(token);
        token=strtok(nullptr," " );
    }
    return nr;
}
char** sorteazaSir(char* x) {
    const int n=numarCuvinte(x);
    char** p = new char*[n];
    char* token=strtok(x," ");
    int index=0;
    //populam tabloul de cuvinte cu cuvintele prezente in sirul primit
    while (token!=nullptr) {
        p[index]=token;
        token=strtok(nullptr," ");
        index++;
    }
    //sortam sirul de pointeri in functie de lungimea cuvintelor
    index=0;
    int j=0;
    while (index < n ) {
        j=index;
        while (j>0 && strlen(p[j-1]) > strlen(p[j])) {
            swap(p[j-1],p[j]);
            j--;
        }
        index++;
    }
    return p;
}


int main() {
    citesteSir(sir,NR_CHAR);
    int n = numarCuvinte(sir);
    char** sortat=sorteazaSir(sir);
    for (int i = 0 ; i < n;i++) {
        cout<<sortat[i]<<" ";
    }
    cout<<endl;
    delete sortat;
    return 0;
}