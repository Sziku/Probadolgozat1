#include <stdio.h>
#include "feladatok.h"


// Feladat: Irj egy weekday nevu fuggvenyt, amely egy datum (ev, honap, nap) alapjan kiszamolja a het napjat
// a Gergely-naptar szerint, Zeller-kongruenciaval. Ne hasznalj tombot.
// A fuggveny terjen vissza egy egesz koddal: 0=Hetfo, 1=Kedd, 2=Szerda, 3=Csutortok, 4=Pentek, 5=Szombat, 6=Vasarnap.
//
// Adj meg egy feladat5(ev, honap, nap) fuggvenyt is, amely a megfelelo magyar nevett irja ki pontosan egy sorba, majd '\n'-t.
//
// Kovetelmenyek:
// - Ne hasznalj tombot (se int[], se string tomb).
// - Zeller-kongruenciat hasznalj. Januar es februar a formula szerint a 13. es 14. honapnak szamit az elozo evben.
// - Fuggvenyek szignaturaja:
//      int  weekday(int ev, int honap, int nap);     // 0..6 (Hetfo..Vasarnap)
//      void feladat5(int ev, int honap, int nap); // kiirja: Hetfo/Kedd/... + '\n'
// - Kimeneti nevek pontosan: Hetfo, Kedd, Szerda, Csutortok, Pentek, Szombat, Vasarnap
//Példa 2000. 1. 1. -> Szombat
//Példa 1970. 1. 1. -> Csuturtok
//Példa 2025. 10. 5. -> Vasarnap

//segítség a zeller_h függvényhez
/* Zeller-kongruencia (Gergely-naptar):
   h = (q + (13*(m+1))/5 + K + K/4 + J/4 + 5*J) mod 7
   ahol: h=0: Szombat, 1: Vasarnap, 2: Hetfo, ..., 6: Pentek
   q=nap, m=3..14 (marc=3, ... jan=13, feb=14), jan/feb az elozo evhez tartozik
   K = ev % 100, J = ev / 100
*/

static int zeller_h(int y, int m, int d) {
   return 0;
}

int weekday(int ev, int honap, int nap) {
   return 0;
}

void feladat5(int ev, int honap, int nap) {

}

/*int main() {
    return 0;
}*/