#include <stdio.h>
#include <time.h>
#include <sys/time.h>

#include "file_reader.c"

static int infect(const int *dims, int x, int y, int radius, float population_matrix[*dims][*dims], int infection_matrix[*dims][*dims], int age_matrix[*dims][*dims], int recovery_time, int numb_infected) {
    //int temp[*dims][*dims];
    //memcpy(temp, infection_matrix, *dims * *dims * sizeof(int));

    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            int manh_dist = abs(x-j) + abs(y-i);
            //printf("%d ",manh_dist);
            if (manh_dist <= radius && manh_dist > 0) {
                if (infection_matrix[i][j] == 0) {
                    float probability = population_matrix[i][j] / (float)manh_dist;
                    //printf("%.3f ", probability);
                    float rand_probability = rand() % 100 / (float)100;

                    if (probability > rand_probability) {
                        infection_matrix[i][j] = 1;
                        numb_infected += 1;
                        //age_matrix[i][j] = 1;
                    }
                }
                //printf("\n");
            } else if (manh_dist == 0) {
                age_matrix[i][j] = age_matrix[i][j] + 1;

                if (age_matrix[i][j] == recovery_time) {
                    infection_matrix[i][j] = recovery_time;
                }
            }
        }
        //printf("\n");
    }

    return numb_infected;
}

int main(void) {

    //File Reading
    //const chat *filename = "test.dat" - test case based on example in CA1
    const char *filename = "pop_5_5.dat";
    const int num_dims = read_num_dims(filename);
    const int *dims = read_dims(filename, num_dims);
    float *data = read_array(filename, dims, num_dims);

    //Initialize vars
    float (*population_matrix)[*dims] = (float (*)[*dims])data;
    int infection_matrix[*dims][*dims];
    int age_matrix[*dims][*dims];
    const int max_runs = 10000;
    int numb_runs = 0;
    const int recovery_time = 4;
    int numb_infected = 0;
    struct timeval start, end;

    //Pick random x, y location to infect cell
    srand(time(NULL));
    int x = rand() % *dims, y = rand() % *dims;

    /* Infection testing probabilities
    float set_probabilities[5][5] = {
        {.9, .9, .9, .7, .25},
        {.9, .9, .325, .6, .25},
        {.9, .1, .4, .7, .25},
        {.9, .9, .9, .2, .2},
        {.9, .9, .9, .02, .25},
    };
*/

    //Set empty age matrix used to store cell infection age and empty infection matrix used for cell infection
    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            infection_matrix[i][j] = 0;
            age_matrix[i][j] = 0;
        }
    }

    infection_matrix[y][x] = 1;
    int radius = 2;

    printf("\n");

    //Print initial infection state with one random cell being infected
    for (int j = 0; j < *dims; j++) {
        for (int k = 0; k < *dims; k++) {
                printf("%d ",infection_matrix[j][k]);
        }
        printf("\n");
    }

    printf("\n");

    //args = int *dims, int x, int y, int radius, float population_matrix[*dims][*dims], int infection_matrix[*dims][*dims], int age_matrix[*dims][*dims]

    //Start timer
    gettimeofday(&start, NULL);

    //Run infection route at least once (hack for mistake in conding)
    infect(dims, x, y, radius, population_matrix, infection_matrix, age_matrix, recovery_time, numb_infected);

    //Run infection routine for N-1 runs due to already running routine at least once
    for (int runs = 0; runs < max_runs-1; runs++) {
        for (int i = 0; i < *dims; i++) {
            for (int j = 0; j < *dims; j++) {
                if (infection_matrix[i][j] == 1) {
                    numb_infected = infect(dims, j, i, radius ,population_matrix, infection_matrix, age_matrix, recovery_time, numb_infected);
                    numb_runs += 1;
                }
            }
        }
    }

    gettimeofday(&end, NULL);

    printf("\n%d", (int)(end.tv_sec - start.tv_sec));
    printf("\n");
    //Print final result
    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            printf("%d ",infection_matrix[i][j]);
        }
        printf("\n");
    }

    const long secs = end.tv_sec - start.tv_sec;

    printf("\nAll infections during simulation: %d", numb_infected);
    printf("\nNumber of actual runs of simulation: %d", numb_runs);
    printf("\nAverage cells infected: %.2f", (float)numb_infected / (float)numb_runs);
    printf("\nAverage time taken: %ld", secs);
    /* Debug
    printf("\n");

    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            printf("%d ",age_matrix[i][j]);
        }
        printf("\n");
    }
    */

    return 0;
}
