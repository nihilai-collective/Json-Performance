
----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1283.86 | 0.0502247 | 6110.27ms | 65103 | 640 | 377555 | 48359.6 | 0.00323413 | 3.94331 | 14.8534 | 2.86816 | 0.0103554 | 1.28882e-05 | 4.80009e-06 | 1(Win) | true |
| simdjson (ondemand) | 665.268 | 0.107013 | 5463.32ms | 65103 | 320 | 3.19179e+06 | 93326.4 | 0.260833 | 7.679 | 28.3854 | 5.66049 | 0.046491 | 1.69923e-05 | 8.06414e-06 | 2(Loss) | true |
