#include <stdio.h>
#include "project.h"

int main(int argc, char *argv[])
{
    OFDMConfig config;
    OFDMResult result;

    const char *filename =
        (argc > 1) ? argv[1] : "sample_input.txt";

    printf("OFDM SIMULATOR\n");

    printf("-------------------------------\n");

    if (!read_input(filename, &config))
    {
        printf("Invalid input data or file error.\n");
        return 1;
    }

    printf("Input file loaded successfully.\n");

    if (!simulate_ofdm(&config, &result))
    {
        printf("OFDM simulation failed.\n");
        return 1;
    }

    display_results(&config, &result);

    return 0;
}
