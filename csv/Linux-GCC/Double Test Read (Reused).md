
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 684.421 | 0.104142 | 968.962ms | 1811 | 640 | 4420.02 | 2523.45 | 0.0240924 | 7.64787 | 33.9177 | 7.00221 | 0.0011475 | 8.88666e-05 | 2.41579e-05 | 1(Win) | true |
| simdjson (ondemand) | 460.842 | 0.0524392 | 1091.04ms | 1811 | 2560 | 9887.48 | 3747.72 | 0.0485218 | 11.2238 | 56.7847 | 11.2662 | 0.0011117 | 0.000136751 | 2.91189e-05 | 2(Loss) | true |
