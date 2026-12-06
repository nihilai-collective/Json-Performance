
----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 737.45 | 0.0779765 | 8339.74ms | 500299 | 160 | 4.07232e+07 | 646989 | 0.0989538 | 6.90293 | 34.6047 | 7.19869 | 0.0196393 | 0.0111114 | 2.6834e-05 | 1(Win) | true |
| simdjson (ondemand) | 423.13 | 0.0844874 | 7120.39ms | 500299 | 80 | 7.26082e+07 | 1.1276e+06 | 0.0181082 | 11.9785 | 63.5518 | 13.1315 | 0.0340226 | 0.0153132 | 4.66471e-05 | 2(Loss) | true |
