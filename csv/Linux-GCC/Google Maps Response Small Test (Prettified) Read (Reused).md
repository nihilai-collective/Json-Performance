
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2994.48 | 0.0739656 | 1042.79ms | 9378 | 640 | 3123.31 | 2986.68 | 0.0598656 | 1.74291 | 8.11079 | 1.39699 | 0.000502173 | 1.49952e-05 | 1.16629e-06 | 1(Win) | true |
| simdjson (ondemand) | 2449.89 | 0.10303 | 1103.5ms | 9378 | 320 | 4526.98 | 3650.6 | 0.0166897 | 2.08589 | 9.0257 | 1.5531 | 0.00133624 | 1.49952e-05 | 6.66453e-07 | 2(Loss) | true |
