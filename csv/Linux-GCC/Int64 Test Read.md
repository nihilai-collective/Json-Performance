
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 766 | 0.0681277 | 880.539ms | 1313 | 2560 | 3175.11 | 1634.69 | 0.00745608 | 6.85623 | 33.4836 | 6.45012 | 0.0010978 | 0.00014429 | 2.73705e-05 | 1(Win) | true |
| simdjson (ondemand) | 397.551 | 0.032309 | 1032.03ms | 1313 | 4890 | 5064.06 | 3149.72 | 0.164072 | 13.0694 | 55.1028 | 10.9018 | 0.00155142 | 0.00010809 | 5.76273e-06 | 2(Loss) | true |
