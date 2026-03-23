#include "kernel.h"

int main(int argc, char** argv) {
    int obj_funct=0, dim, pop;
    int MAX_ITER, NUM_OF_PARTICLES, NUM_OF_DIMENSIONS;

    // It its correct pop=NUM_OF_PARTICLES and dim = NUM_OF_DIMENSIONS??
    if(argc == 3){
        NUM_OF_PARTICLES = std::stoi(argv[1]); 
        NUM_OF_DIMENSIONS = std::stoi(argv[2]);
    } else {
        printf ("\n\t Please specify the \n\t   --Problem Dimensionion: ");
        scanf ("%d", NUM_OF_DIMENSIONS); 
        printf ("\n\t Please specify the \n\t   --Sample Population: ");
        scanf ("%d", NUM_OF_PARTICLES); 
    }

    //const int NUM_OF_PARTICLES = 512;
    //const int NUM_OF_DIMENSIONS = 3;
    //const int MAX_ITER = NUM_OF_DIMENSIONS * pow(10, 4);
    MAX_ITER = dim * pow(10, 4); 

    printf ("\n\n\t Optional Objective function:\n\n\t"
            " 0: Levy 3-dimensional\n\t"
            " 1: Shifted Rastigrin's Function\n\t"
            " 2: Shifted Rosenbrock's Function\n\t"
            " 3: Shifted Griewank's Function \n\t"
            " 4: Shifted Sphere's Function \n\t");
    scanf("%d", &obj_funct);

    float positions[NUM_OF_PARTICLES*NUM_OF_DIMENSIONS];
    float velocities[NUM_OF_PARTICLES*NUM_OF_DIMENSIONS];
    float pBests[NUM_OF_PARTICLES*NUM_OF_DIMENSIONS];
    float gBest[NUM_OF_DIMENSIONS];
    
    printf("Type \t Time \t  \t Minimum\n");
    
        // Initialisation du random
        srand((unsigned) time(NULL));

        for (int i = 0; i < NUM_OF_PARTICLES*NUM_OF_DIMENSIONS; i++) {
            positions[i] = getRandom(START_RANGE_MIN, START_RANGE_MAX);
            pBests[i] = positions[i];
            velocities[i] = 0;
        }

        for (int k = 0; k < NUM_OF_DIMENSIONS; k++)
            gBest[k] = pBests[k];

        clock_t begin = clock();
        cuda_pso(positions, velocities, pBests, gBest);    
        clock_t end = clock();
        printf("GPU \t ");
        printf("%10.3lf \t", (double)(end - begin)/CLOCKS_PER_SEC);
        
        printf(" %f\n", host_fitness_function(obj_funct, gBest));

    return 0;
}
