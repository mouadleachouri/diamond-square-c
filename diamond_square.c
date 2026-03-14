#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

double max(double *heightmap, int side)
{
    int i;
    double max_value = heightmap[0];

    for (i = 1; i < side * side; i++)
        if (heightmap[i] > max_value)
            max_value = heightmap[i];

    return max_value;
}

double min(double *heightmap, int side)
{
    int i;
    double min_value = heightmap[0];

    for (i = 1; i < side * side; i++)
        if (heightmap[i] < min_value)
            min_value = heightmap[i];

    return min_value;
}

double uniform()
{
    /* I know this is not perfect */
    double random_integer = (double)rand();
    return 2.0 * (random_integer / (double)RAND_MAX) - 1.0;
}

void draw_map(double *heightmap, int side)
{
    double norm;
    int b;
    int g;
    int i;
    int r;

    double max_value = max(heightmap, side);
    double min_value = min(heightmap, side);

    printf("P3\n%d %d\n255\n", side, side);
    for (i = 0; i < side * side; i++)
    {
        norm = (heightmap[i] - min_value) / (max_value - min_value);
        if (norm > 0.5)
        {
            r = (int)(255.0 * (2.0 * norm - 1.0));
            g = (int)(255.0 * (2.0 * norm - 1.0));
            b = (int)(255.0 * (2.0 * norm - 1.0));
        }
        else
        {
            r = 255;
            g = 255;
            b = 255;
        }
        printf("%3d %3d %3d\n", r, g, b);
    }
}

double diamond_average(double *heightmap, int side, int step, int i, int j)
{
    int half = step / 2;
    int bl = (i + half) * side + j - half;
    int br = (i + half) * side + j + half;
    int tl = (i - half) * side + j - half;
    int tr = (i - half) * side + j + half;

    return (heightmap[tl] + heightmap[tr] + heightmap[bl] + heightmap[br]) / 4.0;
}

double square_average(double *heightmap, int side, int step, int i, int j)
{
    double sum = 0.0;
    double count = 0.0;
    int half = step / 2;

    if (i - half >= 0)
    {
        sum += heightmap[(i - half) * side + j];
        count += 1.0;
    }
    if (j + half < side)
    {
        sum += heightmap[i * side + j + half];
        count += 1.0;
    }
    if (i + half < side)
    {
        sum += heightmap[(i + half) * side + j];
        count += 1.0;
    }
    if (j - half >= 0)
    {
        sum += heightmap[i * side + j - half];
        count += 1.0;
    }

    return sum / count;
}

void fill_heightmap(double *heightmap, int side, double init_multiplier, double log_decay)
{
    int i;
    int j;
    int iteration;
    int step;
    double noise;

    int log_side = (int)log2((double)side);
    int half;
    double multiplier = init_multiplier;

    for (iteration = 0; iteration < log_side; iteration++)
    {
        step = 1 << (log_side - iteration);
        half = step / 2;

        for (i = half; i < side; i += step)
            for (j = half; j < side; j += step)
            {
                noise = multiplier * uniform();
                heightmap[i * side + j] = diamond_average(heightmap, side, step, i, j) + noise;
            }

        for (i = half; i < side; i += step)
            for (j = 0; j < side; j += step)
            {
                noise = multiplier * uniform();
                heightmap[i * side + j] = square_average(heightmap, side, step, i, j) + noise;
            }

        for (i = 0; i < side; i += step)
            for (j = half; j < side; j += step)
            {
                noise = multiplier * uniform();
                heightmap[i * side + j] = square_average(heightmap, side, step, i, j) + noise;
            }

        multiplier /= pow(2.0, log_decay);
    }
}

int main(int argc, char *argv[])
{
    double *heightmap;
    int i;
    int j;
    int side;

    double corner_values[4] = {0.0, 0.0, 0.0, 0.0};
    double log_decay = 0.95;
    int init_multiplier = 15;
    int log_side = 10;

    /* Command line arguments */
    for (i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-s"))
            log_side = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-v"))
            for (j = 0; j < 4; j++)
                corner_values[j] = atof(argv[++i]);
        else if (!strcmp(argv[i], "-d"))
            log_decay = atof(argv[++i]);
        else if (!strcmp(argv[i], "-m"))
            init_multiplier = atoi(argv[++i]);
        else
        {
            printf("usage: map [-s log-side] [-v top-left top-right bottom-left bottom-right]\n"
                   "           [-d log-decay] [-m initial-multiplier]\n");
            exit(1);
        }
    }

    /* Seed */
    srand(time(NULL));

    /* Initialize array */
    side = (1 << log_side) + 1;
    heightmap = (double *)malloc(side * side * sizeof(double));
    if (heightmap == NULL)
    {
        printf("Insufficient memory");
        exit(0);
    }
    heightmap[0] = corner_values[0];
    heightmap[side - 1] = corner_values[1];
    heightmap[(side - 1) * side] = corner_values[2];
    heightmap[(side - 1) * side + side - 1] = corner_values[3];

    /* Run algorithm */
    fill_heightmap(heightmap, side, init_multiplier, log_decay);
    draw_map(heightmap, side);

    /* Free array */
    free(heightmap);

    return 0;
}
