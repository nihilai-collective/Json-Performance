
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1592.42 | 0.0662293 | 4124.94ms | 56369 | 320 | 159962 | 33758.5 | 0.0434054 | 3.19739 | 13.7871 | 2.68279 | 0.00516651 | 8.59293e-06 | 2.6056e-06 | 1(Win) | true |
| simdjson (ondemand) | 1246.75 | 0.0306879 | 5015.96ms | 56369 | 1280 | 224115 | 43118.4 | 0.236243 | 4.06405 | 15.7723 | 2.81414 | 0.013966 | 2.30485e-05 | 1.17806e-05 | 2(Loss) | true |
