#ifndef PROBADOLGOZAT_TESZTEK_H
#define PROBADOLGOZAT_TESZTEK_H
#include <stdbool.h>

extern char  name[64];
extern int   age;
extern float weight_kg;
extern float height_cm;

void feladat1();
void feladat2();
bool feladat3(float x);
void feladat4();

void feladat5(int ev, int honap, int nap);
int  weekday(int ev, int honap, int nap);
#endif //PROBADOLGOZAT_TESZTEK_H