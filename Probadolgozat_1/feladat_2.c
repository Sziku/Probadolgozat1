#include <stdio.h>
#include "feladatok.h"

//Keszits egy programot, amely egy sorbol, szokozokkel elvalasztva ker be egy szemely adatait, majd egy adott formatumban kiirja azokat.
//Példa
//KI: Kerem a nevet, kort, testsulyt(kg) es magassagot(cm) egy sorban:
//BE: Kiss_Anna 23 55.5 168.2
//KI: Nev=Kiss_Anna, Kor=23, Testsuly=55.5 kg, Magassag=168.2 cm
//Figyelj, hogy az adatokat miben tárolod el, a névet 64 karakterben tároljuk el és ezek GLOBÁLIS változok legyenek!
// az alábbi adatneveket használd: name, age, weight_kg, height_cm
//

char  name[64];
int   age;
float weight_kg;
float height_cm;
void feladat2() {
    printf("Kerem a nevet, kort, testsulyt(kg) es magassagot(cm) egy sorban: ");
    scanf("%s %d %f %f", name, &age, &weight_kg, &height_cm);
    printf("Nev=%s, Kor=%d, Testsuly=%.2f kg, Magassag=%.2f cm\n",name, age, weight_kg, height_cm);
}

