
----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 737.187 | 0.0857974 | 1136.73ms | 3223 | 80 | 1023.77 | 4169.49 | 0.051838 | 7.06124 | 29.2094 | 5.93515 | 0.00646913 | 5.04189e-05 | 3.87837e-06 | 1(Win) | true |
| simdjson (ondemand) | 439.891 | 0.0709514 | 1431.81ms | 3223 | 30 | 737.352 | 6987.4 | 0.203286 | 11.7838 | 51.6131 | 10.5076 | 0.0130624 | 0.000434378 | 0.000279243 | 2(Loss) | true |
