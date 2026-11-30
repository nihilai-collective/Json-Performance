
----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16965.3 | 0.168243 | 756.641ms | 6938 | 160 | 68.8868 | 390.006 | 0.53003 | 0.339839 | 1.02695 | 0.125396 | 0.000144134 | 1.98184e-05 | 1.80167e-06 | 1(Win) | true |
| Glaze | 3367.61 | 0.445536 | 920.017ms | 6960 | 1280 | 98707.5 | 1971 | 0.217008 | 1.55385 | 3.91135 | 0.627299 | 0.000342358 | 2.70519e-05 | 5.83693e-06 | 2(Loss) | true |
| simdjson (reflection) | 491.413 | 0.0721536 | 2079.14ms | 6938 | 4890 | 461530 | 13464.4 | 0.319313 | 10.389 | 38.69 | 7.28993 | 0.00876958 | 0.000324257 | 0.000206209 | 3(Loss) | true |
