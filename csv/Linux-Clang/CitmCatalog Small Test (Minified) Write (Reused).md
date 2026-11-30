
----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6905.94 | 0.283767 | 782.661ms | 3223 | 4890 | 7800.25 | 445.08 | 0.205634 | 0.791533 | 2.53677 | 0.292585 | 0.000311729 | 4.9364e-05 | 1.05961e-05 | 1(Win) | true |
| Glaze | 3291.82 | 0.195532 | 827.268ms | 3223 | 4890 | 16300.2 | 933.736 | 0.591891 | 1.59524 | 4.65095 | 0.652498 | 0.000324737 | 8.70532e-05 | 3.63568e-05 | 2(Loss) | true |
