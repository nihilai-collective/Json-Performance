
----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1109.77 | 0.0573909 | 908.01ms | 2158 | 2560 | 2899.77 | 1854.46 | 0.0665434 | 4.73351 | 16.8489 | 3.33133 | 0.0023309 | 0.000135035 | 5.24936e-05 | 1(Win) | true |
| simdjson (ondemand) | 914.938 | 0.0390186 | 949.799ms | 2158 | 4890 | 3766.79 | 2249.36 | 0.25515 | 5.71301 | 21.7873 | 4.21084 | 0.00217178 | 0.000186399 | 8.36759e-05 | 2(Loss) | true |
