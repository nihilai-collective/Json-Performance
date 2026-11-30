
----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 7164.81 | 0.0627866 | 7430.21ms | 500299 | 2560 | 4.47532e+06 | 66592.5 | 0.145562 | 0.695963 | 2.45188 | 0.241172 | 0.00160206 | 0.00217763 | 1.57773e-05 | 1(Win) | true |
| Glaze | 4972.33 | 0.169041 | 5296.88ms | 500299 | 640 | 1.68386e+07 | 95955.6 | 0.0227419 | 0.99914 | 4.1916 | 0.585192 | 0.00113309 | 0.0217497 | 2.65373e-05 | 2(Loss) | true |
