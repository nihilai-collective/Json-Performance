
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1452.35 | 0.0444703 | 1024.72ms | 4669 | 2560 | 4758.69 | 3065.87 | 0.00927637 | 3.55527 | 14.5764 | 2.78325 | 0.00178254 | 4.01585e-05 | 7.61338e-06 | 1(Win) | true |
| simdjson (ondemand) | 1438.04 | 0.0407425 | 1030.11ms | 4669 | 4890 | 7782.31 | 3096.37 | 0.222398 | 3.59125 | 16.2714 | 2.42065 | 0.00112253 | 3.28495e-05 | 3.63534e-06 | 2(Loss) | true |
