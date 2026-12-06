
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1660.62 | 0.0306334 | 8376.29ms | 500299 | 1280 | 9.91565e+06 | 287316 | 0.0226397 | 3.04156 | 14.7968 | 2.69758 | 0.00974393 | 0.00801084 | 1.29922e-05 | 1(Win) | true |
| simdjson (ondemand) | 1311.09 | 0.0652138 | 5158.71ms | 500299 | 320 | 1.80228e+07 | 363913 | 0.159418 | 3.86536 | 16.6366 | 2.80809 | 0.0160636 | 0.0106324 | 1.85077e-05 | 2(Loss) | true |
