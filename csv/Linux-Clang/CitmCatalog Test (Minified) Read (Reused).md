
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1422.09 | 0.126102 | 9596.31ms | 500299 | 80 | 1.432e+07 | 335508 | 0.0703457 | 3.54683 | 16.5909 | 2.92327 | 0.0117507 | 0.00688458 | 6.84591e-06 | 1(Win) | true |
| simdjson (ondemand) | 1285.91 | 0.174748 | 5232.92ms | 500299 | 40 | 1.6816e+07 | 371039 | 0.0206966 | 3.94958 | 17.4798 | 2.71164 | 0.0136834 | 0.0110669 | 2.0038e-05 | 2(Loss) | true |
