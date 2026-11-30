
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1737.6 | 0.0490336 | 980.428ms | 4669 | 1280 | 2020.9 | 2562.56 | 0.0317879 | 3.00969 | 12.1324 | 2.43457 | 0.00177467 | 8.19903e-05 | 3.71466e-05 | 1(Win) | true |
| simdjson (ondemand) | 1576.84 | 0.0538521 | 1009.57ms | 4669 | 2560 | 5919.98 | 2823.82 | 0.0483513 | 3.28272 | 14.2872 | 2.26365 | 0.00129377 | 3.96565e-05 | 3.01189e-06 | 2(Loss) | true |
