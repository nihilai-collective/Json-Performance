
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1623.9 | 0.0834867 | 843.24ms | 2158 | 160 | 179.118 | 1267.34 | 0.0739193 | 3.2761 | 11.639 | 2.0987 | 0.000463392 | 7.53012e-05 | 2.8962e-06 | 1(Win) | true |
| simdjson (ondemand) | 1543.39 | 0.0414067 | 853.297ms | 2158 | 1280 | 390.215 | 1333.45 | 0.0534615 | 3.44107 | 12.1696 | 2.26506 | 0.000463754 | 7.81974e-05 | 2.28076e-05 | 2(Loss) | true |
