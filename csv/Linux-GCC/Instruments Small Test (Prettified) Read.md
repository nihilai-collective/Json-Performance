
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2414.29 | 0.044815 | 1037.88ms | 7932 | 2560 | 5047.49 | 3133.24 | 0.216918 | 2.14648 | 8.37191 | 1.59191 | 0.00103413 | 1.36413e-05 | 8.86441e-07 | 1(Win) | true |
| simdjson (ondemand) | 2401.74 | 0.112912 | 1035.87ms | 7932 | 160 | 2023.54 | 3149.61 | 0.0188551 | 2.17333 | 9.44453 | 1.4555 | 0.000866742 | 1.73348e-05 | 0 | 2(Loss) | true |
