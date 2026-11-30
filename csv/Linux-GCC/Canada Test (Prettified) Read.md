
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1937.38 | 0.109429 | 7981.02ms | 5212421 | 40 | 3.15339e+08 | 2.56581e+06 | 0.136819 | 2.60387 | 11.9072 | 2.31331 | 0.0103586 | 0.0616307 | 0.0026879 | 1(Win) | true |
| simdjson (ondemand) | 1827.55 | 0.0986466 | 8521.66ms | 5212421 | 40 | 2.87983e+08 | 2.72001e+06 | 0.0694379 | 2.75918 | 12.9964 | 2.28894 | 0.0103511 | 0.0619249 | 0.00158582 | 2(Loss) | true |
