
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 787.502 | 0.0877498 | 828.526ms | 905 | 1280 | 1183.85 | 1095.97 | 0.0587748 | 6.81993 | 33.8862 | 5.70276 | 0.00126813 | 0.000127762 | 2.76243e-05 | 1(Win) | true |
| simdjson (ondemand) | 467.489 | 0.107226 | 904.678ms | 905 | 1280 | 5016.05 | 1846.2 | 0.0786016 | 11.1945 | 50.8133 | 9.59227 | 0.0691739 | 0.000150207 | 3.02141e-05 | 2(Loss) | true |
