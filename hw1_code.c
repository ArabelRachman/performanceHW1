#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <papi.h>
#include <time.h>

int main(int argc, char **argv) {
    int x,y,z;
    long long counters[4];
    int counter_mode = 0;
    size_t n = 800;
    int trials = 1;
   
    /* clock_gettime
    u_int64_t execTime;
    struct timespec tick, tock;
    */

    int PAPI_events_mode0[] = {
        PAPI_TOT_CYC,
        PAPI_TOT_INS,
        PAPI_LST_INS,
        PAPI_FP_INS
    };
    
    int PAPI_events_mode1[] = {
        PAPI_L1_DCA,
        PAPI_L1_DCM,
        PAPI_L2_DCA,
        PAPI_L2_DCM
    };
    
    int *PAPI_events = (counter_mode == 0) ? PAPI_events_mode0 : PAPI_events_mode1;
    PAPI_library_init(PAPI_VER_CURRENT);
    
    double **matrix1 = malloc(n * sizeof(double *));
    for (int i = 0; i < n; ++i) {
        matrix1[i] = malloc(n * sizeof(double));
    }
    double **matrix2 = malloc(n * sizeof(double *));
    for (int i = 0; i < n; ++i) {
        matrix2[i] = malloc(n * sizeof(double));
    }
    double **result = malloc(n * sizeof(double *));
    for (int i = 0; i < n; ++i) {
        result[i] = malloc(n * sizeof(double));
    }

    // printf("number of counters:%d\n", num);

    x = PAPI_start_counters (PAPI_events, 4);

    // clock_gettime(CLOCK_THREAD_CPUTIME_ID, &tick);

    for (int _ = 0;_ < trials;_++) {
        for (int k = 0;k < n;k++) {
            for (int i = 0;i < n;i++) {
                for (int j = 0;j < n;j++) {
                    result[i][j] += matrix1[i][k] * matrix2[k][j];
                }
            }
        }
    }

    /*
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &tock);
    execTime = 1000000000 * (tock.tv_sec - tick.tv_sec) + tock.tv_nsec - tick.tv_nsec;
    printf("elapsed time: %llu nanoseconds\n", (long long unsigned int) (execTime / trials));
    */

    PAPI_read_counters (counters, 4);

    if (counter_mode == 0) {
        printf("total cycles: %lld\ntotal instructions: %lld\ntotal load & store instructions: %lld\ntotal floating point instructions: %lld\n",
                counters[0] / trials, //cycles
                counters[1] / trials, // instructions
                counters[2] / trials, //ld/st instructions
                counters[3] / trials //fp instructions
            );
    } else {
        printf("total L1 accesses: %lld\ntotal L1 misses: %lld\ntotal L2 accesses: %lld\ntotal L2 misses: %lld\n",
        counters[0] / trials, //L1 access
        counters[1] / trials, //L1 miss
        counters[2] / trials, //L2 access
        counters[3] / trials //L2 miss
        );
    }
    

    // clean up around 18 MiB of L1-L3 cache
    double *temp = malloc(2490368 * sizeof(double));

    for (int i = 0;i < 2490368;i++) {
        temp[i] += 1;
    }

    free(temp); 


    free(matrix1);
    free(matrix2);
    free(result);
    return 0;
}