# Branch Predictor Simulator

A C++ simulation framework to evaluate different branch prediction algorithms.

## Supported Predictors
1.  **Always Taken**: Static prediction.
2.  **1-Bit Predictor**: Direct-mapped table of 1-bit counters.
3.  **2-Bit Saturating Counter**: Standard bimodal predictor.
4.  **Gshare**: Global history XORed with PC index.

## Usage

1.  Compile:
    ```bash
    g++ -o bpsim main.cpp
    ```

2.  Run with a trace file:
    ```bash
    ./bpsim traces/sample.trace
    ```

## Trace Format
Each line contains the PC (hex) and the outcome (T/N).
```
1000 T
1004 N
```
