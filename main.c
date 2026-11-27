#include <stdio.h>
#include <time.h>

#include "file_reader.c"

static int infect(const int *dims, int x, int y, float population_matrix[*dims][*dims], int infection_matrix[*dims][*dims], int age_matrix[*dims][*dims], float set_probabilities[5][5]) {
    //int temp[*dims][*dims];
    //memcpy(temp, infection_matrix, *dims * *dims * sizeof(int));

    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            int manh_dist = abs(x-j) + abs(y-i);
            //printf("%d ",manh_dist);
            if (manh_dist <= 2 && manh_dist > 0) {
                if (infection_matrix[i][j] == 0) {
                    float probability = population_matrix[i][j] / (float)manh_dist;
                    printf("%.3f ", probability);
                    //float rand_probability = rand() % 100 / (float)100;

                    if (probability > set_probabilities[i][j]) {
                        infection_matrix[i][j] = 1;
                        //age_matrix[i][j] = 1;
                    }
                }
                //printf("\n");
            } else if (manh_dist == 0) {
                age_matrix[i][j] = age_matrix[i][j] + 1;

                if (age_matrix[i][j] == 2) {
                    infection_matrix[i][j] = 2;
                }
            }
        }
        printf("\n");
    }

    return 0;
}

int main(void) {

    //File Reading
    const char *filename = "test.dat";

    const int num_dims = read_num_dims(filename);
    const int *dims = read_dims(filename, num_dims);
    float *data = read_array(filename, dims, num_dims);

    //Initialize vars
    float (*population_matrix)[*dims] = (float (*)[*dims])data;
    int infection_matrix[*dims][*dims];
    int age_matrix[*dims][*dims];
    const int numb_runs = 3;
    srand(time(NULL));
    //Other
    int x = rand() % *dims, y = rand() % *dims;
    float set_probabilities[5][5] = {
        {.9, .9, .9, .7, .25},
        {.9, .9, .325, .6, .25},
        {.9, .1, .4, .7, .25},
        {.9, .9, .9, .2, .2},
        {.9, .9, .9, .02, .25},
    };

    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            infection_matrix[i][j] = 0;
            age_matrix[i][j] = 0;
        }
    }

    infection_matrix[y][x] = 1;
    //age_matrix[y][x] = 1;
    int infect_count = 1;
    
    printf("\n");

    for (int j = 0; j < *dims; j++) {
        for (int k = 0; k < *dims; k++) {
                printf("%d ",infection_matrix[j][k]);
        }
        printf("\n");
    }

    printf("\n");

    //int *dims, int x, int y, float population_matrix[*dims][*dims], int infection_matrix[*dims][*dims], int age_matrix[*dims][*dims]
    infect(dims, x, y, population_matrix, infection_matrix, age_matrix, set_probabilities);

    for (int runs = 0; runs < numb_runs-1; runs++) {
        for (int i = 0; i < *dims; i++) {
            for (int j = 0; j < *dims; j++) {
                if (infection_matrix[i][j] == 1) {
                    infect(dims, j, i, population_matrix, infection_matrix, age_matrix, set_probabilities);
                }
            }
        }
    }


    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            printf("%d ",infection_matrix[i][j]);
        }
        printf("\n");
    }

    printf("\n");

    for (int i = 0; i < *dims; i++) {
        for (int j = 0; j < *dims; j++) {
            printf("%d ",age_matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}
