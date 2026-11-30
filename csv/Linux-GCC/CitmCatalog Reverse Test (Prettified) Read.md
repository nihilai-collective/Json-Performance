
----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1515.31 | 0.07235 | 9328.19ms | 1151920 | 640 | 1.76075e+08 | 724971 | 0.208582 | 3.33578 | 15.9229 | 3.20244 | 0.00989804 | 0.0388925 | 5.90604e-05 | 1(Win) | true |
| simdjson (ondemand) | 918.905 | 0.101251 | 7625.39ms | 1151920 | 30 | 4.39565e+07 | 1.19551e+06 | 0.0499594 | 5.49667 | 28.3024 | 5.71885 | 0.0152398 | 0.0743375 | 8.00692e-05 | 2(Loss) | true |
