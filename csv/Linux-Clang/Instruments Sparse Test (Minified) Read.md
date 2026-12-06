
----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4947.01 | 0.138953 | 2787.6ms | 108313 | 80 | 67344.2 | 20880.3 | 0.187909 | 1.02309 | 5.51406 | 0.852529 | 0.000852852 | 3.693e-06 | 2.53894e-06 | 1(Win) | true |
| simdjson (ondemand) | 4186.83 | 0.0339616 | 3184.67ms | 108313 | 2560 | 179725 | 24671.5 | 0.00944214 | 1.22107 | 6.08258 | 0.765338 | 0.00183846 | 7.23092e-06 | 3.61005e-06 | 2(Loss) | true |
