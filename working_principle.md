# Working Principle of OFDM Simulator

## 1. Introduction

Orthogonal Frequency Division Multiplexing (OFDM)
is a digital modulation technique that divides a
high-speed data stream into multiple low-speed
parallel data streams.

Each stream is transmitted using a separate
orthogonal subcarrier.

## 2. BPSK Modulation

The input binary data is converted into BPSK symbols.

Binary 0 is represented by +1.
Binary 1 is represented by -1.

This produces complex-valued modulation symbols.

## 3. IFFT Processing

The Inverse Fast Fourier Transform (IFFT) converts
the frequency-domain symbols into a time-domain
OFDM signal.

It combines multiple orthogonal subcarriers into
a single transmitted waveform.

## 4. Cyclic Prefix Insertion

A cyclic prefix is added to the beginning of the
OFDM symbol.

It is created by copying the last samples of the
time-domain OFDM signal.

The cyclic prefix helps reduce inter-symbol
interference caused by multipath propagation.

## 5. Multipath Channel

The transmitted signal passes through a simulated
multipath channel.

The channel is represented using multiple
complex-valued coefficients.

Convolution is performed to represent the
channel's effect on the transmitted signal.

## 6. Cyclic Prefix Removal

At the receiver, the cyclic prefix is removed.

The remaining samples are used for frequency-domain
signal processing.

## 7. FFT Processing

The Fast Fourier Transform (FFT) converts the
received time-domain signal back into the
frequency domain.

This separates the individual subcarriers.

## 8. Channel Equalization

The frequency response of the channel is calculated
using the FFT of the channel coefficients.

Zero-forcing equalization is performed by dividing
each received subcarrier by its corresponding
channel frequency response.

## 9. BPSK Demodulation

The equalized symbols are converted back into
binary data.

Positive real values represent binary 0.

Negative real values represent binary 1.

## 10. BER Calculation

The recovered bits are compared with the original
transmitted bits.

Bit Error Rate is calculated using:

BER = Number of Incorrect Bits / Total Number of Bits

A lower BER indicates better data recovery.

## Conclusion

The OFDM Simulator demonstrates the basic
transmitter and receiver operations of an OFDM
communication system using C programming.
