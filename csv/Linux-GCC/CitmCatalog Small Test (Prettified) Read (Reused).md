
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2624.51 | 0.0729303 | 1116.61ms | 9739 | 640 | 4263.13 | 3538.88 | 0.0273378 | 1.98493 | 8.51869 | 1.46699 | 0.000854811 | 1.37976e-05 | 3.52962e-06 | 1(Win) | true |
| simdjson (ondemand) | 2265.91 | 0.109884 | 1170.88ms | 9739 | 80 | 1622.93 | 4098.95 | 0.0445434 | 2.29675 | 9.15962 | 1.47535 | 0.00260935 | 1.92525e-05 | 7.701e-06 | 2(Loss) | true |
