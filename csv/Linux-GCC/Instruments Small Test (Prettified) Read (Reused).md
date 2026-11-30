
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2579.94 | 0.108059 | 1018.27ms | 7932 | 80 | 803.072 | 2932.06 | 0.125607 | 2.02447 | 7.91541 | 1.48815 | 0.00124338 | 1.89107e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2559.58 | 0.0848599 | 1020.05ms | 7932 | 1280 | 8050.85 | 2955.38 | 0.0546638 | 2.03212 | 8.98399 | 1.35086 | 0.000793365 | 2.08806e-05 | 3.15179e-06 | 2(Loss) | true |
