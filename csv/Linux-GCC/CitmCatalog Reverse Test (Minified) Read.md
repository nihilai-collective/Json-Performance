
----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 723.31 | 0.0725001 | 8486.21ms | 500299 | 640 | 1.46375e+08 | 659637 | 0.0303453 | 6.99784 | 34.5703 | 7.19949 | 0.0212729 | 0.0137963 | 0.000133289 | 1(Win) | true |
| simdjson (ondemand) | 415.556 | 0.140321 | 7306.72ms | 500299 | 30 | 7.78698e+07 | 1.14815e+06 | 0.00173905 | 12.1863 | 63.4886 | 13.1093 | 0.035164 | 0.0181182 | 0.000197549 | 2(Loss) | true |
