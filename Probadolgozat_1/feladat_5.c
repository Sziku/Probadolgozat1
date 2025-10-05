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


/* Zeller-kongruencia (Gergely-naptar):
   h = (q + (13*(m+1))/5 + K + K/4 + J/4 + 5*J) mod 7
   ahol: h=0: Szombat, 1: Vasarnap, 2: Hetfo, ..., 6: Pentek
   q=nap, m=3..14 (marc=3, ... jan=13, feb=14), jan/feb az elozo evhez tartozik
   K = ev % 100, J = ev / 100
*/

static int zeller_h(int y, int m, int d) {
    int yy = y;
    int mm = m;
    if (mm == 1) { mm = 13; yy = y - 1; }
    else if (mm == 2) { mm = 14; yy = y - 1; }

    int q = d;
    int K = yy % 100;
    int J = yy / 100;
    int h = (q + (13 * (mm + 1)) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
    return h; /* 0=Sat,1=Sun,2=Mon,...,6=Fri */
}

int weekday(int ev, int honap, int nap) {
    int h = zeller_h(ev, honap, nap);
    /* zeller h: 2=Mon,... 0=Sat,1=Sun
       szeretnenk: 0=Hetfo,...,6=Vasarnap
       transzformacio: mon_index = (h + 5) % 7
       ellenorzes: h=2 (Mon) -> (2+5)%7=0 OK; h=1 (Sun) -> 6 OK
    */
    int monidx = (h + 5) % 7;
    return monidx; /* 0..6 */
}

void feladat5(int ev, int honap, int nap) {
    int w = weekday(ev, honap, nap);
    switch (w) {
        case 0: printf("Hetfo\n"); break;
        case 1: printf("Kedd\n"); break;
        case 2: printf("Szerda\n"); break;
        case 3: printf("Csutortok\n"); break;
        case 4: printf("Pentek\n"); break;
        case 5: printf("Szombat\n"); break;
        case 6: printf("Vasarnap\n"); break;
        default: printf("Ismeretlen\n"); break;
    }
}
