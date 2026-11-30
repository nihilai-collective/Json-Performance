
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1924.3 | 0.0909411 | 986.147ms | 4215 | 640 | 2309.68 | 2088.94 | 0.207137 | 2.68623 | 12.8762 | 2.00166 | 0.000816652 | 3.29923e-05 | 1.1121e-06 | 1(Win) | true |
| Glaze | 1287.31 | 0.0366985 | 1086.22ms | 4215 | 4890 | 6421.48 | 3122.59 | 0.0376065 | 3.97696 | 18.9934 | 3.56726 | 0.00102783 | 6.4479e-05 | 1.10619e-05 | 2(Loss) | true |
| simdjson (reflection) | 1271.27 | 0.101247 | 1096.81ms | 4215 | 80 | 819.923 | 3161.97 | 0.00632476 | 4.02997 | 16.6702 | 3.3879 | 0.00310498 | 6.22776e-05 | 8.8968e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1166.05 | 0.196906 | 1127.45ms | 4215 | 30 | 1382.29 | 3447.3 | 0.169501 | 4.38807 | 21.4548 | 3.19075 | 0.00255437 | 3.95413e-05 | 7.90826e-06 | 4(Loss) | true |
