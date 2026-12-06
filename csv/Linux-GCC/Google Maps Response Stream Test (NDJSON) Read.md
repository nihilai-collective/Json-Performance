
----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1372.06 | 0.0841128 | 9628.55ms | 4203059 | 80 | 4.83062e+08 | 2.92142e+06 | 0.167089 | 3.67166 | 17.4695 | 3.15018 | 0.0161586 | 0.0881199 | 0.00284839 | 1(Win) | true |
| simdjson (ondemand) | 1042.27 | 0.0725484 | 6062.41ms | 4203059 | 80 | 6.22759e+08 | 3.8458e+06 | 0.273183 | 4.86414 | 18.8661 | 3.56508 | 0.0273578 | 0.0871702 | 0.00392024 | 2(Loss) | true |
