#include "feladatok.h"
#include <stdbool.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>   // pipe, dup, dup2, read, close
#include <stdlib.h>   // malloc, free

static float g_score = 0;
enum { F1A = 1, F1B = 1, F2A =1, F2B = 1, F2C = 1, F2D = 1, F3A = 1, F3B = 1, F3C = 1, F3D = 1, F3E = 1 , F4A = 3, F4B = 2, F5A = 1, F5B = 1, F5C = 1, F5D = 1, F5E = 1};
static const float G_MAX_SCORE = 20;
static char* capture_stdout(void (*fn)(void)) {
    int pipefd[2];
    assert_return_code(pipe(pipefd), 0); // pipefd[0]=read, pipefd[1]=write

    int saved_stdout = dup(fileno(stdout));
    assert_true(saved_stdout >= 0);

    fflush(stdout);
    assert_return_code(dup2(pipefd[1], fileno(stdout)), 0);
    close(pipefd[1]); // stdout most a pipe iras vege

    // fuggveny futtatasa
    fn();

    // visszaallitjuk stdout-ot
    fflush(stdout);
    assert_return_code(dup2(saved_stdout, fileno(stdout)), 0);
    close(saved_stdout);

    // beolvassuk a kimenetet
    char buf[256];
    ssize_t n = read(pipefd[0], buf, sizeof(buf) - 1);
    close(pipefd[0]);

    assert_true(n >= 0);
    buf[(n < 0) ? 0 : n] = '\0';

    char *out = (char*)malloc((size_t)n + 1);
    assert_non_null(out);
    memcpy(out, buf, (size_t)n + 1);
    return out;
}

static void test_feladat1a(void **state) {
    (void)state;
    char *out = capture_stdout(feladat1);

    const char *expected_no_nl = "Arduino UNO Rev.4";
    size_t want_len = strlen(expected_no_nl);

    // Keressuk az elso '\n'-t (ha van), es csak addig hasonlitunk
    char *nl = strchr(out, '\n');
    size_t have_len = nl ? (size_t)(nl - out) : strlen(out);

    bool ok = (have_len == want_len) && (strncmp(out, expected_no_nl, want_len) == 0);

    if (ok) {
        g_score += F1A;
        printf("[OK] feladat1 szoveg pontos (+%d pont)\n", F1A);
    } else {
        printf("[HIBA] feladat1 szoveg: vart='%s' kapott='%.*s' (+0)\n",
               expected_no_nl, (int)have_len, out);
    }

    free(out);
    assert_true(ok); // cmocka PASS/FAIL
}
static void test_feladat1b(void **state) {
    (void)state;
    char *out = capture_stdout(feladat1);

    size_t len = strlen(out);
    bool ok = (len > 0) && (out[len - 1] == '\n');

    if (ok) {
        g_score += F1B;
        printf("[OK] feladat1 sorvege '\\n' megvan (+%d pont)\n", F1B);
    } else {
        printf("[HIBA] feladat1 sorvege: hianyzik a newline (+0)\n");
    }

    free(out);
    assert_true(ok); // cmocka PASS/FAIL
}

static char* run_with_io(const char* input, void (*fn)(void)) {
    /* stdout -> pipe */
    int out_pipe[2];
    assert_return_code(pipe(out_pipe), 0);
    int saved_stdout = dup(fileno(stdout));
    assert_true(saved_stdout >= 0);
    fflush(stdout);
    assert_return_code(dup2(out_pipe[1], fileno(stdout)), 0);
    close(out_pipe[1]);

    /* stdin <- pipe (input) */
    int in_pipe[2];
    assert_return_code(pipe(in_pipe), 0);
    int saved_stdin = dup(fileno(stdin));
    assert_true(saved_stdin >= 0);
    assert_return_code(dup2(in_pipe[0], fileno(stdin)), 0);
    close(in_pipe[0]);
    if (input && *input) {
        ssize_t w = write(in_pipe[1], input, strlen(input));
        assert_true(w >= 0);
    }
    close(in_pipe[1]); /* EOF a scanf-nek */

    /* futtatjuk */
    fn();

    /* visszaallitas */
    fflush(stdout);
    assert_return_code(dup2(saved_stdout, fileno(stdout)), 0);
    close(saved_stdout);
    assert_return_code(dup2(saved_stdin, fileno(stdin)), 0);
    close(saved_stdin);

    /* kiolvasas */
    char buf[2048];
    ssize_t n = read(out_pipe[0], buf, sizeof(buf) - 1);
    close(out_pipe[0]);
    assert_true(n >= 0);
    buf[(n < 0) ? 0 : n] = '\0';

    char *out = (char*)malloc((size_t)n + 1);
    assert_non_null(out);
    memcpy(out, buf, (size_t)n + 1);
    return out;
}
static void test_feladat2a(void **state) {
    (void)state;
    const char *in = "Kiss_Anna 23 55.5 168.2\n";
    char *out = run_with_io(in, feladat2);

    const char *expected_prompt =
        "Kerem a nevet, kort, testsulyt(kg) es magassagot(cm) egy sorban: ";

    bool ok = (strncmp(out, expected_prompt, strlen(expected_prompt)) == 0);

    if (ok) {
        g_score += F2A;
        printf("[OK] Prompt szoveg pontos (+%d)\n", F2A);
    } else {
        printf("[HIBA] Prompt nem egyezik.\nVart:   '%s'\nKapott: '%.80s...'\n",
               expected_prompt, out);
    }

    free(out);
    assert_true(ok);
}

/* (2) Egy soros, szokozos bemenet elfogadasa, es helyes ertékek */
static void test_feladat2b(void **state) {
    (void)state;
    const char *in = "Kiss_Anna 23 55.5 168.2\n";
    char *out = run_with_io(in, feladat2);
    (void)out; /* itt nem a teljes output a lenyeg */

    bool ok = (strcmp(name, "Kiss_Anna") == 0) &&
              (age == 23) &&
              (weight_kg > 55.49f && weight_kg < 55.51f) &&
              (height_cm > 168.19f && height_cm < 168.21f);

    if (ok) {
        g_score += F2B;
        printf("[OK] Egy soros input feldolgozva (+%d)\n", F2B);
    } else {
        printf("[HIBA] Input feldolgozasa hibas. name='%s' age=%d w=%.3f h=%.3f\n",
               name, age, weight_kg, height_cm);
    }

    free(out);
    assert_true(ok);
}

/* (3) Tipusellenorzes: name char[64], age int, weight_kg float, height_cm float
      _Generic segitsegevel (fordito altal ellenorzott kifejezes futasi ertekkel) */
#define IS_CHAR_ARR_64(x) _Generic(&(x), \
char (*)[64]: 1, \
const char (*)[64]: 1, \
volatile char (*)[64]: 1, \
const volatile char (*)[64]: 1, \
default: 0)
#define IS_INT(x)   _Generic(&(x), int *: 1, const int *: 1, volatile int *: 1, const volatile int *: 1, default: 0)
#define IS_FLOAT(x) _Generic(&(x), float *: 1, const float *: 1, volatile float *: 1, const volatile float *: 1, default: 0)

static void test_feladat2c(void **state) {
    (void)state;

    bool ok_name_arr  = IS_CHAR_ARR_64(name);
    bool ok_age       = IS_INT(age);
    bool ok_weight    = IS_FLOAT(weight_kg);
    bool ok_height    = IS_FLOAT(height_cm);
    bool ok_size      = (sizeof(name) == 64);

    if (!ok_name_arr) printf("[HIBA] name nem char[64]\n");
    if (!ok_age)      printf("[HIBA] age nem int\n");
    if (!ok_weight)   printf("[HIBA] weight_kg nem float\n");
    if (!ok_height)   printf("[HIBA] height_cm nem float\n");
    if (!ok_size)     printf("[HIBA] sizeof(name) != 64, kapott: %zu\n", sizeof(name));

    bool ok = ok_name_arr && ok_age && ok_weight && ok_height && ok_size;

    if (ok) {
        g_score += F2C;
        printf("[OK] Tipusok megfelelnek (+%d)\n", F2C);
    }

    /* cmocka-assert: így nem marad „magányos” kifejezés, ezért nincs unreachable-warning */
    assert_true(ok);
}

/* (4) Kimenet pontos formatuma */
static void test_feladat2d(void **state) {
    (void)state;
    /* ujat futtatunk, hogy determinisztikus legyen a kimenet */
    const char *in = "Kiss_Anna 23 55.5 168.2\n";
    char *out = run_with_io(in, feladat2);

    const char *prompt =
        "Kerem a nevet, kort, testsulyt(kg) es magassagot(cm) egy sorban: ";
    char expected[256];
    snprintf(expected, sizeof(expected),
             "%sNev=Kiss_Anna, Kor=23, Testsuly=55.50 kg, Magassag=168.20 cm\n",
             prompt);

    bool ok = (strcmp(out, expected) == 0);

    if (ok) {
        g_score += F2D;
        printf("[OK] Kimenet formatuma pontos (+%d)\n", F2D);
    } else {
        printf("[HIBA] Kimenet nem pontos.\nVart:   \"%s\"\nKapott: \"%s\"\n",
               expected, out);
    }

    free(out);
    assert_true(ok);
}

// Segedfuggveny: ugyanazzal a keplettel kiszamoljuk az elvart y-t,
// hogy hatar eseteit is precizen tudjuk generalni.
static float ref_y(float x) {
    return powf(x, 2.0f) + 2.0f * sqrtf(fabsf(x)) - 5.0f;
}

static void acc_assert(bool ok, float weight, const char* okmsg, const char* errmsg) {
    if (ok) {
        g_score += weight;
        printf("[OK] %s (+%.2f pont)\n", okmsg, weight);
    } else {
        printf("[HIBA] %s (+0)\n", errmsg);
    }
    assert_true(ok); /* cmocka PASS/FAIL */
}

static void test_feladat3a(void **state) {
    (void)state;
    (void)state;
    float x = 4.0f;  /* y = 16 + 2*2 - 5 = 15 (10..20 között) */
    bool ok = feladat3(x);
    acc_assert(ok, F3A,
               "y 10..20 kozott (x=4.0)",
               "Belso tartomanyt rosszul itelte meg (x=4.0)");


}
static float find_x_for_target(float target) {
    float best_x = 0.0f, best_err = 1e30f;
    for (float x = 0.0f; x <= 10.0f; x += 0.0005f) {
        float err = fabsf(ref_y(x) - target);
        if (err < best_err) { best_err = err; best_x = x; }
    }
    return best_x;
}

static void test_feladat3b(void **state) {
    (void)state;
    float x = 0.0f; /* y = -5 -> biztosan < 10 */
    float y = ref_y(x);
    bool ok = (y < 10.0f) && !feladat3(x);
    acc_assert(ok, F3B,
               "y < 10 es feladat3 false (x=0.0)",
               "y < 10, de feladat3 true-t adott (x=0.0)");
}

static void test_feladat3c(void **state) {
    (void)state;
    float x = 5.0f; /* y = 25 + 2*sqrt(5) - 5 > 20 */
    float y = ref_y(x);
    bool ok = (y > 20.0f) && !feladat3(x);
    acc_assert(ok, F3C,
               "y > 20 es feladat3 false (x=5.0)",
               "y > 20, de feladat3 true-t adott (x=5.0)");
}



static void test_feladat3d(void **state) {
    (void)state;
    const float T = 10.0f;
    float x = find_x_for_target(T);
    float y = ref_y(x);
    /* elég kicsi eltérés + in_range-nek igaznak kell lennie a zárt intervallum miatt */
    bool ok = fabsf(y - T) < 0.05f && feladat3(x);
    if (!ok) {
        printf("  debug: x=%.6f, y=%.6f (cel=10.0)\n", x, y);
    }
    acc_assert(ok, (float) F3D * 0.5,
               "also hatar (10.0) befoglalasa helyes",
               "also hatar kornyeken nem igaz");
}

static float find_x_for_y_at_most(float target) {
    float lo = 0.0f, hi = 1.0f;
    /* bovitsuk a jobb oldali hatart, amig y(hi) >= target */
    while (ref_y(hi) < target) hi *= 2.0f;
    /* binaris keresés: lo mindig <= target, hi mindig >= target */
    for (int i = 0; i < 60; ++i) {
        float mid = 0.5f * (lo + hi);
        float y   = ref_y(mid);
        if (y <= target) lo = mid; else hi = mid;
    }
    return lo; /* y(lo) <= target */
}

static void test_feladat3e(void **state) {
    (void)state;
    const float T = 20.0f;
    float x = find_x_for_y_at_most(T);
    float y = ref_y(x);
    bool ok = (y <= T + 1e-5f) && feladat3(x);  /* zárt intervallum miatt igaznak kell lennie */
    if (!ok) printf("  debug: x=%.6f y=%.6f (cel=20.0)\n", x, y);
    acc_assert(ok, F3E * 0.5,
               "felso hatar (20.0) befoglalasa helyes",
               "felso hatar kornyeken nem igaz");
}

/* 1) az elso sor pontosan a 10 elem helyes sorrendben, szokozokkel */
static void test_feladat4a(void **state) {
    (void)state;
    char *out = capture_stdout(feladat4);

    const char *expected_first = "0 1 1 2 3 5 8 13 21 34\n";

    const char *nl = strchr(out, '\n');
    bool ok = false;

    if (nl) {
        size_t first_len = (size_t)(nl - out) + 1; // beleértve a '\n'-t
        ok = (first_len == strlen(expected_first)) &&
             (memcmp(out, expected_first, first_len) == 0);
    }

    if (!ok) {
        printf("  debug (kapott 1. sor): \"");
        for (const char *p = out; *p && *p!='\n'; ++p) putchar(*p);
        printf("\\n\"\n");
    }

    acc_assert(ok, F4A,
               "Fibonacci elso 10 elem pontosan az elso sorban",
               "Az elso sor nem pontos (Fibonacci elso 10 elem)");
    free(out);
}

/* 2) a masodik sor kizárólag az osszeg (88) legyen, uj sorral zerve */
static void test_feladat4b(void **state) {
    (void)state;
    char *out = capture_stdout(feladat4);

    const char *first_nl = strchr(out, '\n');
    bool ok = false;
    if (first_nl) {
        const char *second_line = first_nl + 1;
        const char *expected_second = "88\n";
        ok = (strcmp(second_line, expected_second) == 0);
        if (!ok) {
            printf("  debug (kapott 2. sor): \"%s\"\n", second_line);
        }
    } else {
        printf("  debug: nincs elso sor newline, nem talalhato a masodik sor\n");
    }

    acc_assert(ok, F4B,
               "Osszeg a masodik sorban pontosan 88",
               "A masodik sor nem pontos (nem 88 az osszeg)");
    free(out);
}


/* 2000-01-01: Szombat => kod 5 */
static void test_feladat5a(void **state) {
    (void)state;
    int w = weekday(2000, 1, 1);
    bool ok = (w == 5);
    acc_assert(ok, F5A,
               "2000-01-01 -> Szombat (kod 5)",
               "2000-01-01 hetnap kod hibas");
}

/* 1970-01-01: Csutortok => kod 3 */
static void test_feladat5b(void **state) {
    (void)state;
    int w = weekday(1970, 1, 1);
    bool ok = (w == 3);
    acc_assert(ok, F5B,
               "1970-01-01 -> Csutortok (kod 3)",
               "1970-01-01 hetnap kod hibas");
}

/* 2024-02-29: Csutortok => kod 3 (szokoev, jan/feb korrekcio) */
static void test_feladat5c(void **state) {
    (void)state;
    int w = weekday(2024, 2, 29);
    bool ok = (w == 3);
    acc_assert(ok, F5C,
               "2024-02-29 -> Csutortok (kod 3)",
               "2024-02-29 hetnap kod hibas");
}

/* 2025-10-05: Vasarnap => kod 6 */
static void test_feladat5d(void **state) {
    (void)state;
    int w = weekday(2025, 10, 5);
    bool ok = (w == 6);
    acc_assert(ok, F5D,
               "2025-10-05 -> Vasarnap (kod 6)",
               "2025-10-05 hetnap kod hibas");
}

/* ---- stdout elkapása ---- */
static char* capture_stdout2(void (*fn)(int,int,int), int y, int m, int d) {
    int pipefd[2];
    assert_return_code(pipe(pipefd), 0);

    int saved_stdout = dup(fileno(stdout));
    assert_true(saved_stdout >= 0);

    fflush(stdout);
    assert_return_code(dup2(pipefd[1], fileno(stdout)), 0);
    close(pipefd[1]);

    fn(y,m,d); /* pl. print_weekday */

    fflush(stdout);
    assert_return_code(dup2(saved_stdout, fileno(stdout)), 0);
    close(saved_stdout);

    char buf[256];
    ssize_t n = read(pipefd[0], buf, sizeof(buf) - 1);
    close(pipefd[0]);
    assert_true(n >= 0);
    buf[(n < 0) ? 0 : n] = '\0';

    char *out = (char*)malloc((size_t)n + 1);
    assert_non_null(out);
    memcpy(out, buf, (size_t)n + 1);
    return out;
}

/* print_weekday: tobb datumra pontos szoveg (newline-lal) */
static void test_feladat5e(void **state) {
    (void)state;
    char *o1 = capture_stdout2(feladat5, 2000, 1, 1);   // Szombat
    char *o2 = capture_stdout2(feladat5, 1970, 1, 1);   // Csutortok
    char *o3 = capture_stdout2(feladat5, 2025, 10, 5);  // Vasarnap

    bool ok = strcmp(o1, "Szombat\n")   == 0 &&
              strcmp(o2, "Csutortok\n") == 0 &&
              strcmp(o3, "Vasarnap\n")  == 0;

    if (!ok) {
        printf("  debug: o1=\"%s\" o2=\"%s\" o3=\"%s\"\n", o1, o2, o3);
    }

    free(o1); free(o2); free(o3);
    acc_assert(ok, F5E,
               "print_weekday pontos kiiras (tobb datumra)",
               "print_weekday kiiras hibas");
}



int main() {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_feladat1a),
        cmocka_unit_test(test_feladat1b),
        cmocka_unit_test(test_feladat2a),
        cmocka_unit_test(test_feladat2b),
        cmocka_unit_test(test_feladat2c),
        cmocka_unit_test(test_feladat2d),
        cmocka_unit_test(test_feladat3a),
        cmocka_unit_test(test_feladat3b),
        cmocka_unit_test(test_feladat3c),
        cmocka_unit_test(test_feladat3d),
        cmocka_unit_test(test_feladat3e),
        cmocka_unit_test(test_feladat4a),
        cmocka_unit_test(test_feladat4b),
        cmocka_unit_test(test_feladat5a),
        cmocka_unit_test(test_feladat5b),
        cmocka_unit_test(test_feladat5c),
        cmocka_unit_test(test_feladat5d),
        cmocka_unit_test(test_feladat5e),
    };

    int failed = cmocka_run_group_tests(tests, NULL, NULL);

    // Osszegzes (sulyozott)
    printf("\nPontszam: %.2f / %.2f\n", g_score, G_MAX_SCORE);

    // Opcionális: siker/sikertelen osszegzo uzenet
    if (failed == 0) {
        printf("Eredmeny: SIKERES (minden teszt atment)\n");
    } else {
        printf("Eredmeny: SIKERTELEN (%d teszt bukott)\n", failed);
    }

    return failed;
}