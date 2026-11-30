
----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1671.94 | 0.126577 | 7549ms | 2090326 | 40 | 9.11073e+07 | 1.19232e+06 | 0.0596422 | 2.98637 | 9.88933 | 0.875174 | 0.00523038 | 0.0522037 | 6.8231e-05 | 1(Win) | true |
| simdjson (reflection) | 1573.49 | 0.06935 | 8022.74ms | 2090326 | 160 | 1.23513e+08 | 1.26692e+06 | 0.208111 | 3.18445 | 10.1384 | 0.578353 | 0.0048875 | 0.0508221 | 0.000118866 | 2(Loss) | true |
| Glaze | 1437.08 | 0.0794913 | 8786.74ms | 2090234 | 160 | 1.9453e+08 | 1.38712e+06 | 0.19046 | 3.44933 | 9.59424 | 0.598256 | 0.0117721 | 0.0697004 | 0.000776127 | 3(Loss) | true |
