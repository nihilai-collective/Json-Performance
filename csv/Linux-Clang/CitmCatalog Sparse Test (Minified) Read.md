
----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5372.32 | 0.017521 | 9614.23ms | 500299 | 4890 | 1.18403e+06 | 88811.3 | 0.0702656 | 0.948324 | 4.96211 | 0.787347 | 0.00094162 | 1.19013e-05 | 6.71991e-06 | 1(Win) | true |
| simdjson (ondemand) | 4860.85 | 0.145051 | 5381.56ms | 500299 | 40 | 810845 | 98156.1 | 0.0199212 | 1.04204 | 5.51255 | 0.723242 | 0.000996254 | 8.34501e-05 | 1.21927e-05 | 2(Loss) | true |
