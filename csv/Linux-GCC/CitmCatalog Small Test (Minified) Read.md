
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1265.73 | 0.167051 | 961.3ms | 3223 | 30 | 493.697 | 2428.4 | 0.0824266 | 4.13742 | 16.0164 | 3.04995 | 0.00185128 | 5.17117e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1082.45 | 0.0424577 | 1000.78ms | 3223 | 4890 | 7107.7 | 2839.58 | 0.425197 | 4.78793 | 17.8024 | 3.17158 | 0.00278215 | 8.99085e-05 | 3.36919e-05 | 2(Loss) | true |
