
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1931.04 | 0.116511 | 992.654ms | 4215 | 2560 | 15058.6 | 2081.65 | 0.0740489 | 2.67541 | 12.9006 | 2.01566 | 0.000681717 | 8.84119e-05 | 3.23436e-05 | 1(Win) | true |
| Glaze | 1199.89 | 0.0662501 | 1116.97ms | 4215 | 4890 | 24087.7 | 3350.09 | 0.110504 | 4.26068 | 19.9125 | 3.87189 | 0.00198978 | 6.98159e-05 | 1.77572e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1181.69 | 0.113942 | 1118.69ms | 4215 | 2560 | 38459.2 | 3401.69 | 0.114632 | 4.32718 | 19.3893 | 3.21945 | 0.00308339 | 5.48636e-05 | 1.07503e-05 | 3(Loss) | true |
