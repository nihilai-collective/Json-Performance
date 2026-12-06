
----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9368.33 | 0.070225 | 6386.85ms | 1151920 | 320 | 2.16997e+06 | 117263 | 0.252181 | 0.543128 | 2.85696 | 0.35562 | 0.000543202 | 0.00751266 | 1.17467e-06 | 1(Win) | true |
| simdjson (ondemand) | 8317.08 | 0.05136 | 7122.33ms | 1151920 | 160 | 736332 | 132084 | 0.0193096 | 0.606677 | 3.20191 | 0.346156 | 0.00103709 | 0.0101622 | 2.60435e-07 | 2(Loss) | true |
