
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 1124.53 | 0.0751653 | 1133.4ms | 4215 | 2560 | 18481.1 | 3574.59 | 0.0848808 | 4.54436 | 21.4993 | 3.22937 | 0.00424526 | 8.97094e-05 | 3.17875e-05 | 1(Win) | true |
| Jsonifier (generic) | 1037.33 | 0.050254 | 1162.94ms | 4215 | 2560 | 9708.22 | 3875.07 | 0.111949 | 4.94979 | 16.8695 | 3.82207 | 0.00182829 | 4.82837e-05 | 7.0433e-06 | 2(Loss) | true |
