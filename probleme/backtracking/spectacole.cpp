#include <iostream>
using namespace std;

#define nr NR_SPECTACOLE
class spectacol {
public:
    int inceput, final;
    spectacol() {
        inceput=-1;
        final=-1;
    }
    spectacol(int i,int f) {
        inceput=i;
        final=f;
    }
};
spectacol spectacol1{1,3},
          spectacol2{3,5},
          spectacol3{0,6},
          spectacol4{5,7},
          spectacol5{3,9},
          spectacol6{5,9},
          spectacol7{6,10},
          spectacol8{8,11};
constexpr int NR_SPECTACOLE=8;
spectacol sir[NR_SPECTACOLE]={spectacol1,spectacol2,spectacol3,spectacol4,spectacol5,spectacol6,spectacol7,spectacol8};

void sorteaza() {
    int i=0;
    while (i < nr) {
        int j = 0 ;
        while (j < i) {
            if (sir[j].final>=sir[j+1].final) {
                swap(sir[j],sir[j+1]);
            }
            j++;
        }
        i++;
    }
}
spectacol* programeaza() {
    sorteaza();
    auto* copie=new spectacol[nr];
    copie[0]=sir[0];
    int j=0;
    for (int i = 1 ; i < nr; i++) {
        if (sir[i].inceput >= copie[j].final) {
            copie[++j]=sir[i];

        }
    }
    return copie;
}
int main() {
    spectacol* test=programeaza();
    for (int i = 0 ; i < nr ; i++)
        cout<<"["<<test[i].inceput<<","<<test[i].final<<"]"<<"\n";
    delete[] test;
    return 0;
}