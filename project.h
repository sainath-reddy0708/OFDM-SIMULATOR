#ifndef PROJECT_H
#define PROJECT_H

#define MAX_SUBCARRIERS 64
#define MAX_CHANNEL_TAPS 16
#define PI 3.14159265358979323846

typedef struct
{
    double real;
    double imag;
} Complex;

typedef struct
{
    int num_subcarriers;
    int cyclic_prefix;
    int num_bits;
    int channel_length;

    int bits[MAX_SUBCARRIERS];
    Complex channel[MAX_CHANNEL_TAPS];

} OFDMConfig;

typedef struct
{
    int recovered_bits[MAX_SUBCARRIERS];
    double ber;
} OFDMResult;

/* Complex number operations */

Complex complex_add(Complex a, Complex b);
Complex complex_sub(Complex a, Complex b);
Complex complex_mul(Complex a, Complex b);
Complex complex_div(Complex a, Complex b);

/* Utility functions */

int read_input(const char *filename, OFDMConfig *config);
void display_results(const OFDMConfig *config,
                     const OFDMResult *result);

/* OFDM processing functions */

void fft(Complex *input, Complex *output, int n);
void ifft(Complex *input, Complex *output, int n);

int simulate_ofdm(const OFDMConfig *config,
                  OFDMResult *result);

#endif
