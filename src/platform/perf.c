#include "perf.h"
#include "dtekv-lib.h"

#define PERF_COUNT 9

static const char *perf_names[PERF_COUNT] = {
    "Cycles (mcycle): ",
    "Instructions (minstret): ",
    "Memory instructions (hpm3): ",
    "I-cache misses (hpm4): ",
    "D-cache misses (hpm5): ",
    "I-cache stalls (hpm6): ",
    "D-cache stalls (hpm7): ",
    "Data hazard stalls (hpm8): ",
    "ALU stalls (hpm9): ",
};

/*
Läser räknare nummer `counter` (0-8, samma ordning som perf_names).
Registrets namn måste stå direkt i instruktionen, därför ett case per räknare.
*/
static unsigned int read_register(int counter) {
    unsigned int value = 0;

    switch (counter) {
        case 0: 
            asm volatile ("csrr %0, mcycle" : "=r"(value)); 
            break;
        case 1: 
            asm volatile ("csrr %0, minstret" : "=r"(value)); 
            break;
        case 2: 
            asm volatile ("csrr %0, mhpmcounter3" : "=r"(value)); 
            break;
        case 3: 
            asm volatile ("csrr %0, mhpmcounter4" : "=r"(value)); 
            break;
        case 4: 
            asm volatile ("csrr %0, mhpmcounter5" : "=r"(value)); 
            break;
        case 5: 
            asm volatile ("csrr %0, mhpmcounter6" : "=r"(value)); 
            break;
        case 6: 
            asm volatile ("csrr %0, mhpmcounter7" : "=r"(value)); 
            break;
        case 7: 
            asm volatile ("csrr %0, mhpmcounter8" : "=r"(value)); 
            break;
        case 8: 
            asm volatile ("csrr %0, mhpmcounter9" : "=r"(value)); 
            break;
    }

    return value;
}

/*
Nollställer alla nio räknare (både låga och höga 32 bitar).
Anropa där mätningen ska börja.
*/
void perf_reset(void) {
    asm volatile ("csrw mcycle, x0");
    asm volatile ("csrw mcycleh, x0");
    asm volatile ("csrw minstret, x0");
    asm volatile ("csrw minstreth, x0");
    asm volatile ("csrw mhpmcounter3, x0");
    asm volatile ("csrw mhpmcounter3h, x0");
    asm volatile ("csrw mhpmcounter4, x0");
    asm volatile ("csrw mhpmcounter4h, x0");
    asm volatile ("csrw mhpmcounter5, x0");
    asm volatile ("csrw mhpmcounter5h, x0");
    asm volatile ("csrw mhpmcounter6, x0");
    asm volatile ("csrw mhpmcounter6h, x0");
    asm volatile ("csrw mhpmcounter7, x0");
    asm volatile ("csrw mhpmcounter7h, x0");
    asm volatile ("csrw mhpmcounter8, x0");
    asm volatile ("csrw mhpmcounter8h, x0");
    asm volatile ("csrw mhpmcounter9, x0");
    asm volatile ("csrw mhpmcounter9h, x0");
}

/*
Läser alla räknare först och skriver ut dem sedan,
så att utskriften inte räknas med i värdena.
*/
void perf_print(void) {
    unsigned int v[PERF_COUNT];

    for (int i = 0; i < PERF_COUNT; i++)
        v[i] = read_register(i);

    print("\n--- Hardware counters ---\n");
    for (int i = 0; i < PERF_COUNT; i++) {
        print((char *) perf_names[i]);
        print_dec(v[i]);
        print("\n");
    }
}