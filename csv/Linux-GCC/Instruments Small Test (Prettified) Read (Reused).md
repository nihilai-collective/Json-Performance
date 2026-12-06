
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2640.7 | 0.0695958 | 1018.52ms | 7932 | 320 | 1271.87 | 2864.6 | 0.084398 | 1.97849 | 7.96256 | 1.48399 | 0.000960902 | 2.36384e-05 | 6.30358e-06 | 1(Win) | true |
| simdjson (ondemand) | 2509.67 | 0.0633768 | 1026.17ms | 7932 | 1280 | 4670.92 | 3014.15 | 0.182078 | 2.05859 | 8.9821 | 1.35174 | 0.000440955 | 2.50173e-05 | 5.61413e-06 | 2(Loss) | true |
