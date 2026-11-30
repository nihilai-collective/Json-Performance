
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3248.92 | 0.107472 | 888.423ms | 4857 | 320 | 751.275 | 1425.7 | 0.280251 | 1.63114 | 6.45954 | 1.12127 | 0.000357088 | 4.95419e-05 | 1.41548e-05 | 1(Win) | true |
| Glaze | 2569.74 | 0.103595 | 924.657ms | 4857 | 320 | 1115.8 | 1802.52 | 0.0938806 | 2.05112 | 8.52357 | 1.58616 | 0.0014039 | 3.98909e-05 | 2.57361e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2081.31 | 0.0640123 | 968.008ms | 4857 | 4890 | 9924.3 | 2225.52 | 0.0276491 | 2.50793 | 10.0972 | 1.54232 | 0.000953108 | 6.19349e-05 | 2.04204e-05 | 3(Loss) | true |
| simdjson (reflection) | 1827.13 | 0.0620508 | 1006.36ms | 4857 | 2560 | 6334.79 | 2535.12 | 0.015591 | 2.8408 | 11.4301 | 1.81449 | 0.00074152 | 6.69137e-05 | 1.14204e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1555.34 | 0.0822615 | 1041.86ms | 4857 | 1280 | 7682.31 | 2978.13 | 0.0841629 | 3.34572 | 11.9263 | 2.17274 | 0.00246197 | 8.702e-05 | 3.63522e-05 | 5(Loss) | true |
