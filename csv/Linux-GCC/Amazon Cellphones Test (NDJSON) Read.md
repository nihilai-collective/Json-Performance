
----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6296.96 | 0.0905652 | 4988.83ms | 277673 | 160 | 232085 | 42053.5 | 0.0573048 | 0.814353 | 3.90656 | 0.647077 | 0.00256464 | 1.08041e-06 | 1.57559e-07 | 1(Win) | true |
| simdjson (ondemand) | 4637.57 | 0.0373733 | 6455.14ms | 277673 | 1280 | 582934 | 57100.9 | 0.061006 | 1.09796 | 4.45668 | 0.707396 | 0.00285893 | 4.92655e-06 | 3.45505e-06 | 2(Loss) | true |
