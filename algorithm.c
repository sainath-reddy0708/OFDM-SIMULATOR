#include <stdio.h>
#include <math.h>
#include <string.h>
#include "project.h"

/* FFT implementation using DFT */

void fft(Complex *input, Complex *output, int n)
{
    for (int k = 0; k < n; k++)
    {
        output[k].real = 0.0;
        output[k].imag = 0.0;

        for (int t = 0; t < n; t++)
        {
            double angle =
                -2.0 * PI * k * t / n;

            Complex w;

            w.real = cos(angle);
            w.imag = sin(angle);

            Complex temp =
                complex_mul(input[t], w);

            output[k] =
                complex_add(output[k], temp);
        }
    }
}

/* IFFT implementation */

void ifft(Complex *input, Complex *output, int n)
{
    for (int k = 0; k < n; k++)
    {
        output[k].real = 0.0;
        output[k].imag = 0.0;

        for (int t = 0; t < n; t++)
        {
            double angle =
                2.0 * PI * k * t / n;

            Complex w;

            w.real = cos(angle);
            w.imag = sin(angle);

            Complex temp =
                complex_mul(input[t], w);

            output[k] =
                complex_add(output[k], temp);
        }

        output[k].real /= n;
        output[k].imag /= n;
    }
}

/* Complete OFDM simulation */

int simulate_ofdm(const OFDMConfig *config,
                  OFDMResult *result)
{
    int n = config->num_subcarriers;
    int cp = config->cyclic_prefix;
    int channel_len = config->channel_length;

    Complex modulated[MAX_SUBCARRIERS];
    Complex time_signal[MAX_SUBCARRIERS];

    Complex transmitted[MAX_SUBCARRIERS * 2];

    Complex received[MAX_SUBCARRIERS * 2];

    Complex received_time[MAX_SUBCARRIERS];

    Complex frequency_signal[MAX_SUBCARRIERS];

    Complex channel_frequency[MAX_SUBCARRIERS];

    Complex equalized[MAX_SUBCARRIERS];

    int total_length = n + cp;

    memset(transmitted, 0, sizeof(transmitted));
    memset(received, 0, sizeof(received));

    /* Step 1: BPSK modulation */

    for (int i = 0; i < n; i++)
    {
        modulated[i].real =
            (config->bits[i] == 0) ? 1.0 : -1.0;

        modulated[i].imag = 0.0;
    }

    /* Step 2: IFFT */

    ifft(modulated, time_signal, n);

    /* Step 3: Cyclic prefix insertion */

    for (int i = 0; i < cp; i++)
    {
        transmitted[i] =
            time_signal[n - cp + i];
    }

    for (int i = 0; i < n; i++)
    {
        transmitted[cp + i] =
            time_signal[i];
    }

    /* Step 4: Multipath channel convolution */

    for (int i = 0; i < total_length; i++)
    {
        for (int j = 0; j < channel_len; j++)
        {
            if (i + j < total_length + channel_len - 1)
            {
                received[i + j] =
                    complex_add(
                        received[i + j],
                        complex_mul(
                            transmitted[i],
                            config->channel[j]
                        )
                    );
            }
        }
    }

    /* Step 5: Remove cyclic prefix */

    for (int i = 0; i < n; i++)
    {
        received_time[i] =
            received[cp + i];
    }

    /* Step 6: FFT at receiver */

    fft(received_time, frequency_signal, n);

    /* Step 7: Calculate channel frequency response */

    Complex channel_time[MAX_SUBCARRIERS];

    for (int i = 0; i < n; i++)
    {
        channel_time[i].real = 0.0;
        channel_time[i].imag = 0.0;
    }

    for (int i = 0; i < channel_len; i++)
    {
        channel_time[i] =
            config->channel[i];
    }

    fft(channel_time, channel_frequency, n);

    /* Step 8: Frequency-domain equalization */

    for (int i = 0; i < n; i++)
    {
        double magnitude =
            channel_frequency[i].real *
            channel_frequency[i].real +
            channel_frequency[i].imag *
            channel_frequency[i].imag;

        if (magnitude < 1e-12)
        {
            printf("Error: Channel has a zero frequency response.\n");
            return 0;
        }

        equalized[i] =
            complex_div(
                frequency_signal[i],
                channel_frequency[i]
            );
    }

    /* Step 9: BPSK demodulation */

    int errors = 0;

    for (int i = 0; i < n; i++)
    {
        result->recovered_bits[i] =
            (equalized[i].real < 0.0) ? 1 : 0;

        if (result->recovered_bits[i] != config->bits[i])
        {
            errors++;
        }
    }

    /* Step 10: BER calculation */

    result->ber =
        (double)errors / config->num_bits;

    return 1;
}
