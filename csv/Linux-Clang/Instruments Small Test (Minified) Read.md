
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1498.42 | 0.0612429 | 1016.88ms | 4669 | 1280 | 4239.38 | 2971.6 | 0.0798331 | 3.48227 | 14.5112 | 2.73977 | 0.00184076 | 2.82783e-05 | 2.00792e-06 | 1(Win) | true |
| simdjson (ondemand) | 1451.27 | 0.125949 | 1026.96ms | 4669 | 320 | 4778.46 | 3068.14 | 0.0664525 | 3.59321 | 16.2786 | 2.42086 | 0.00193832 | 4.3505e-05 | 4.01585e-06 | 2(Loss) | true |
