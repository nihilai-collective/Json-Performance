
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 941.775 | 0.0458545 | 1149.55ms | 4215 | 2560 | 9806.3 | 4268.26 | 0.240225 | 5.46942 | 24.3993 | 4.43606 | 0.00297691 | 5.68098e-05 | 2.15006e-05 | 1(Win) | true |
| Jsonifier (generic) | 689.617 | 0.0380259 | 1307.08ms | 4215 | 4890 | 24024.1 | 5828.94 | 0.37075 | 7.45327 | 27.0785 | 5.53167 | 0.00504358 | 5.42905e-05 | 1.96494e-05 | 2(Loss) | true |
