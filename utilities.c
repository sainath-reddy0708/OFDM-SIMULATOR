#include <stdio.h>
#include "project.h"

Complex complex_add(Complex a, Complex b)
{
    Complex result;

    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;

    return result;
}

Complex complex_sub(Complex a, Complex b)
{
    Complex result;

    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;

    return result;
}

Complex complex_mul(Complex a, Complex b)
{
    Complex result;

    result.real =
        a.real * b.real - a.imag * b.imag;

    result.imag =
        a.real * b.imag + a.imag * b.real;

    return result;
}

Complex complex_div(Complex a, Complex b)
{
    Complex result;

    double denominator =
        b.real * b.real + b.imag * b.imag;

    if (denominator < 1e-12)
    {
        result.real = 0.0;
        result.imag = 0.0;
        return result;
    }

    result.real =
        (a.real * b.real + a.imag * b.imag)
        / denominator;

    result.imag =
        (a.imag * b.real - a.real * b.imag)
        / denominator;

    return result;
}

int read_input(const char *filename, OFDMConfig *config)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Error: Unable to open input file.\n");
        return 0;
    }

    if (fscanf(file, "%d %d %d",
               &config->num_subcarriers,
               &config->cyclic_prefix,
               &config->num_bits) != 3)
    {
        fclose(file);
        return 0;
    }

    if (config->num_subcarriers <= 0 ||
        config->num_subcarriers > MAX_SUBCARRIERS ||
        config->cyclic_prefix < 0 ||
        config->cyclic_prefix >= config->num_subcarriers ||
        config->num_bits != config->num_subcarriers)
    {
        fclose(file);
        return 0;
    }

    for (int i = 0; i < config->num_bits; i++)
    {
        if (fscanf(file, "%d", &config->bits[i]) != 1 ||
            (config->bits[i] != 0 && config->bits[i] != 1))
        {
            fclose(file);
            return 0;
        }
    }

    if (fscanf(file, "%d", &config->channel_length) != 1 ||
        config->channel_length <= 0 ||
        config->channel_length > MAX_CHANNEL_TAPS ||
        config->channel_length > config->cyclic_prefix + 1)
    {
        fclose(file);
        return 0;
    }

    for (int i = 0; i < config->channel_length; i++)
    {
        if (fscanf(file, "%lf %lf",
                   &config->channel[i].real,
                   &config->channel[i].imag) != 2)
        {
            fclose(file);
            return 0;
        }
    }

    fclose(file);
    return 1;
}

void display_results(const OFDMConfig *config,
                     const OFDMResult *result)
{
    printf("\n========== OFDM SIMULATION ==========\n");

    printf("Number of Subcarriers : %d\n",
           config->num_subcarriers);

    printf("Cyclic Prefix Length  : %d\n",
           config->cyclic_prefix);

    printf("\nTransmitted Bits:\n");

    for (int i = 0; i < config->num_bits; i++)
    {
        printf("%d ", config->bits[i]);
    }

    printf("\n\nReceived Bits:\n");

    for (int i = 0; i < config->num_bits; i++)
    {
        printf("%d ", result->recovered_bits[i]);
    }

    printf("\n\nBit Error Rate (BER): %.6f\n",
           result->ber);

    printf("\n=====================================\n");
}
