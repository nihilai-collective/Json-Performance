
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2924.07 | 0.0736704 | 5309.5ms | 1151920 | 320 | 2.45134e+07 | 375694 | 0.00275732 | 1.726 | 7.95623 | 1.30535 | 0.00530099 | 0.033088 | 1.08949e-05 | 1(Win) | true |
| simdjson (ondemand) | 2720.65 | 0.190554 | 5649.75ms | 1151920 | 30 | 1.77606e+07 | 403784 | 0.441832 | 1.86695 | 8.27744 | 1.21099 | 0.00618969 | 0.0352399 | 3.19756e-05 | 2(Loss) | true |
