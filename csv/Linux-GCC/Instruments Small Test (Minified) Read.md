
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1564.02 | 0.208256 | 1008.21ms | 4669 | 30 | 1054.59 | 2846.97 | 0.030451 | 3.33942 | 12.9964 | 2.60977 | 0.00193475 | 2.14179e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1460.88 | 0.0591217 | 1027.91ms | 4669 | 2560 | 8312.93 | 3047.97 | 0.0890473 | 3.5457 | 15.0595 | 2.43885 | 0.000993504 | 4.61823e-05 | 9.03566e-06 | 2(Loss) | true |
