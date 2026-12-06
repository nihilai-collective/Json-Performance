
----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4666.44 | 0.0401107 | 1246.12ms | 25388 | 4890 | 21179.5 | 5188.51 | 0.0788375 | 1.09983 | 5.47369 | 0.873011 | 0.00152075 | 7.13668e-06 | 1.15186e-06 | 1(Win) | true |
| simdjson (ondemand) | 3989.39 | 0.0609944 | 1336.93ms | 25388 | 1280 | 17540.2 | 6069.07 | 0.273582 | 1.29136 | 5.86895 | 0.903498 | 0.00169054 | 7.1392e-06 | 1.01549e-06 | 2(Loss) | true |
