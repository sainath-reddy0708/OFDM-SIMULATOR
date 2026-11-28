#include <stdio.h>
#include <assert.h>
#include "project.h"

int main(void)
{
    OFDMConfig config = {0};
    OFDMResult result = {0};

    config.num_subcarriers = 8;
    config.cyclic_prefix = 2;
    config.num_bits = 8;
    config.channel_length = 2;

    int test_bits[8] = {1, 0, 1, 1, 0, 0, 1, 0};

    for (int i = 0; i < 8; i++)
    {
        config.bits[i] = test_bits[i];
    }

    config.channel[0].real = 0.8;
    config.channel[0].imag = 0.0;

    config.channel[1].real = 0.2;
    config.channel[1].imag = 0.0;

    assert(simulate_ofdm(&config, &result) == 1);

    for (int i = 0; i < 8; i++)
    {
        assert(result.recovered_bits[i] == test_bits[i]);
    }

    assert(result.ber == 0.0);

    printf("All OFDM test cases passed successfully!\n");

    return 0;
}
