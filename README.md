# OFDM Simulator

## Description

The OFDM Simulator is a C-based project that
demonstrates the working principle of Orthogonal
Frequency Division Multiplexing.

It simulates the basic transmitter and receiver
operations of a digital communication system.

The project uses BPSK modulation, IFFT, FFT,
cyclic prefix insertion, multipath channel
convolution, channel equalization, and BER
calculation.

## Features

- BPSK modulation
- OFDM signal generation
- IFFT processing
- Cyclic prefix insertion
- Multipath channel simulation
- Cyclic prefix removal
- FFT processing
- Frequency-domain equalization
- BPSK demodulation
- Bit Error Rate calculation
- Input file support
- Test case verification

## Technologies Used
Programming Language: C
Compiler: GCC Compiler
Signal Processing: FFT and IFFT Algorithms
Modulation Technique: BPSK Modulation
Communication Technology: Orthogonal Frequency Division Multiplexing (OFDM)
Channel Modeling: Multipath Channel Simulation
Equalization Technique: Zero-Forcing Equalization
Build Tool: GNU Make (Makefile)
Testing: C Assertions

## Repository Structure

OFDM-Simulator/
│
├── src/
│   ├── main.c
│   ├── algorithm.c
│   ├── utilities.c
│   └── project.h
│
├── tests/
│   └── test.c
│
├── sample_input.txt
├── sample_output.txt
├── working_principle.md
├── README.md
└── Makefile
|__ LICENSE

## Compilation

Compile the main program using:

make

## Execution

Run the simulator using:

./ofdm_simulator

To provide another input file:

./ofdm_simulator sample_input.txt

## Testing

Compile and execute the test program:

make test

## Sample Input

8 2 8
1 0 1 1 0 0 1 0
2
0.8 0.0
0.2 0.0

## Sample Output

Transmitted Bits:
1 0 1 1 0 0 1 0

Received Bits:
1 0 1 1 0 0 1 0

Bit Error Rate (BER): 0.000000

## Working Principle

1. Binary data is converted into BPSK symbols.
2. IFFT generates the time-domain OFDM signal.
3. A cyclic prefix is added to the signal.
4. The signal passes through a multipath channel.
5. The receiver removes the cyclic prefix.
6. FFT converts the received signal into the
   frequency domain.
7. Channel equalization compensates for channel effects.
8. BPSK demodulation recovers the binary data.
9. BER is calculated by comparing transmitted
   and received bits.

## Scope

- Simulates the fundamental OFDM transmitter and receiver operations, including modulation, FFT/IFFT processing, cyclic prefix handling, and multipath channel effects.
- Supports configurable subcarrier counts, channel coefficients, and binary input data for studying basic OFDM signal processing and bit recovery.

## Limitations

1. The simulator supports only BPSK modulation and does not implement QPSK or QAM techniques.
2. It uses a simplified multipath channel model without real-time wireless transmission.
3. AWGN noise, fading, Doppler shift, and carrier frequency offset are not implemented.
4. The DFT and IDFT calculations use a basic computational approach rather than an optimized FFT algorithm.
5. The simulator does not support real-time hardware communication or advanced channel estimation techniques.

## Applications

- Digital communication learning
- OFDM transmitter and receiver study
- Wireless communication fundamentals
- Signal processing experiments
- Academic mini-projects

## Author
Sainath Reddy

## Language
C Programming language

## Domain
Electronics and Communication Engineering(ECE)

## License
Released under MIT License.see LICENSE
