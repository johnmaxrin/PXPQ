#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include "../autoregex/includes/regexapi.h"  
#define NUM_PATTERNS 5
#define NUM_STRINGS 5
#define ITERATIONS 10000000

Cache *global_cache;

int main()
{
    double start, end;
    start = omp_get_wtime();  

    
    global_cache = (Cache *)malloc(sizeof(Cache));
    if (!global_cache)
    {
        fprintf(stderr, "Memory allocation failed for global cache\n");
        return EXIT_FAILURE;
    }
    global_cache->size = 0;

    
    char patterns[NUM_PATTERNS][20] = {
        "a.*",   
        "b.*",  
        "a.", 
        "hello",  
        "c.*d.*e.*"    
    };

    char test_strings[NUM_STRINGS][20] = {
        "aaaaaaaa",
        "ba",
        "123456",
        "hello world",
        "ccddee"
    };

    #pragma omp parallel num_threads(10)
    {
        
        Cache *local_cache = (Cache *)malloc(sizeof(Cache));
        local_cache->size = 0;

        #pragma omp for
        for (int i = 0; i < ITERATIONS; ++i)
        {
            int pattern_idx = i % NUM_PATTERNS;
            int string_idx = i % NUM_STRINGS;
            int res = regexapi(patterns[pattern_idx], test_strings[string_idx], local_cache);
	    printf("Res: %d\n",res);
        }

        free(local_cache);  
    }

    end = omp_get_wtime();  

    printf("Time taken: %f seconds\n", end - start);

    free(global_cache);  

    return 0;
}

