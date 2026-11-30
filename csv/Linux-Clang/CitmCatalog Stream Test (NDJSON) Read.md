
----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1481.47 | 0.040691 | 9720.33ms | 4525120 | 80 | 1.12399e+08 | 2.91299e+06 | 0.0716041 | 3.40795 | 16.5887 | 2.84099 | 0.0105935 | 0.0780445 | 0.00108147 | 1(Win) | true |
| simdjson (ondemand) | 1327.92 | 0.0854217 | 5213.04ms | 4525120 | 40 | 3.08255e+08 | 3.2498e+06 | 0.0998534 | 3.8042 | 17.2168 | 2.63095 | 0.0126889 | 0.0779191 | 0.00293782 | 2(Loss) | true |
