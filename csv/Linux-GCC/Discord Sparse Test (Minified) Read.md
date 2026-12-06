
----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2469.06 | 0.0290495 | 2900.26ms | 56369 | 2560 | 102408 | 21772.5 | 0.0999832 | 2.07136 | 9.81136 | 1.73271 | 0.00421174 | 1.90708e-05 | 1.04155e-05 | 1(Win) | true |
| simdjson (ondemand) | 2115.69 | 0.0410184 | 3261.23ms | 56369 | 1280 | 139041 | 25409 | 0.0302488 | 2.42314 | 10.1489 | 1.70765 | 0.00592951 | 7.0961e-06 | 2.43928e-06 | 2(Loss) | true |
