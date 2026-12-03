#include <stdio.h>
#include <time.h>
#include <sys/time.h>

#include "file_reader.c"

static int infect(const int *dims, const int x, const int y, const int radius, float population_matrix[*dims][*dims], int temp_matrix[*dims][*dims]) {
    int infection_count = 0;

    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            int manh_dist = abs(x-j) + abs(y-i);
            if (manh_dist <= radius) {
                if (temp_matrix[i][j] == 0) {
                    float probability = population_matrix[i][j] / (float)manh_dist;
                    float rand_probability = rand() % 100 / (float)100;

                    if (probability > rand_probability) {
                        temp_matrix[i][j] = 1;
                        infection_count += 1;
                    }
                }
            }
        }
    }

    return infection_count;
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
    int max_runs = 1000;
    int recovery_time = 2;
    int numb_runs = 0;
    int numb_infected = 0;
    int radius = 2;
    struct timeval start, end;

    //Pick random x, y location to infect cell
    srand(time(NULL));
    int x = rand() % *dims, y = rand() % *dims;

    /* Debugging pre-set so I can check if behavior is correct
    int x = 3, y = 2;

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
        }
    }

    infection_matrix[y][x] = 1;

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

    //Run loop for N amount of runs
    for (int runs = 0; runs < max_runs; runs++) {
        //Copy of array is required to avoid infection routine running on freshly infected cells on same cycle
        int temp[*dims][*dims];
        memcpy(temp, infection_matrix, *dims * *dims * sizeof(int));
        //Scan for all cells
        for (int i = 0; i < *dims; i++) {
            for (int j = 0; j < *dims; j++) {
                //Lazy to fix, if cell is infected and not recovered, then run infection routine
                //Do not have good way to set cell to value of 2 so keep it at max recovery rate value for immunity
                if (infection_matrix[i][j] > 0 && infection_matrix[i][j] < recovery_time) {
                    numb_infected += infect(dims, j, i, radius ,population_matrix, temp);
                    //Age current cell one step after cycle of infecting
                    if (temp[i][j] < recovery_time) {
                        temp[i][j] += 1;
                    }
                    numb_runs += 1;
                }
            }
        }

        //Update original infected cell matrix using copy
        memcpy(infection_matrix, temp, *dims * *dims * sizeof(int));
    }

    //End timer
    gettimeofday(&end, NULL);
    //Print final infection matrix result
    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            printf("%d ",infection_matrix[i][j]);
        }
        printf("\n");
    }

    //Calculate actual seconds for code execution
    const double secs = end.tv_sec - start.tv_sec;
    double time_taken = 1.0E-6 * ((secs*1000000) + (end.tv_usec - start.tv_usec));

    //Print results
    printf("\nAll infections during simulation: %d", numb_infected);
    printf("\nNumber of actual runs of simulation: %d", numb_runs);
    printf("\nAverage cells infected: %.2f", (float)numb_infected / (float)numb_runs);
    printf("\nAverage time taken in seconds: %f", time_taken);
    printf("\n");

    //Done :)
    return 0;
}
