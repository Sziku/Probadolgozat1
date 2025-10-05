#include <stdio.h>
#include "feladatok.h"


// A feladat4 függvényben írasd ki egy sorban, szókozzel elválasztvaa
// a Fibonacci-sorozat elso 10 elemét (0-tol indulva), majd a következő sorban ezen elemek összeget.
//
// Elvart kimenet pontosan:
// 0 1 1 2 3 5 8 13 21 34
// 88
//
// Kovetelmenyek:
// - A Fibonacci-sorozatot for-ciklussal allitsd elo.
// - Kiiras: elso sor a 10 elem, masodik sor az osszeg (endl/uj sor mindket sor vegen).



void feladat4() {
    int a = 0, b = 1;
    int sum = 0;

    /* elso 10 elem: 0,1,1,2,3,5,8,13,21,34 */
    for (int i = 0; i < 10; ++i) {
        int val;
        if (i == 0)      val = 0;
        else if (i == 1) val = 1;
        else {
            val = a + b;
            a = b;
            b = val;
        }
        sum += val;
        printf("%d%s", val, (i < 9) ? " " : "\n");
    }

    printf("%d\n", sum);
}
