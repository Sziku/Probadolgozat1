#include <stdio.h>
#include "feladatok.h"
#include <stdbool.h>
#include <math.h>

//Írj meg ezt a függvényt: y = powf(x,2) + 2*sqrtf(|x|) - 5 a metódus igazat ad vissza, ha y ket határertek között van
//ami 10.0f és 20.0f, különben hamisat.
//Csak float értékeket használunk, a konstans számoknál is figyelj erre
//segítség: abszolútérték :fabsf(), négyzetgyök: sqrtf, hatvány: powf itt az f-ek a float-ban adja vissza az értéket
//jelentik

bool feladat3(float x) {
    float y = powf(x, 2.0f)
            + 2.0f * sqrtf(fabsf(x))
            - 5.0f;

    const float LOWER = 10.0f;
    const float UPPER = 20.0f;
    return (y >= LOWER) && (y <= UPPER);
}
