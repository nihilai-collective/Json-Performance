
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15099.8 | 0.16617 | 8000.79ms | 1151920 | 30 | 438457 | 72752.8 | 0.0570099 | 0.340076 | 1.86578 | 0.113597 | 0.000420139 | 0.00418357 | 7.20536e-06 | 1(Win) | true |
| simdjson (stage-1) | 13774 | 0.0231827 | 8764.81ms | 1151920 | 2560 | 875170 | 79755.8 | 0.0022251 | 0.372708 | 1.738 | 0.0731284 | 0.000290246 | 0.00459309 | 2.79086e-06 | 2(Loss) | true |
