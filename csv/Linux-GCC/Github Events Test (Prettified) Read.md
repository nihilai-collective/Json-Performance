
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17382.1 | 0.0449737 | 1084.1ms | 65103 | 80 | 206.446 | 3571.9 | 0.136994 | 0.299889 | 1.54142 | 0.0770932 | 8.29455e-05 | 3.84007e-06 | 3.84007e-07 | 1(Win) | true |
| simdjson (stage-1) | 16699.9 | 0.0802389 | 1096.2ms | 65103 | 320 | 2847.69 | 3717.81 | 0.103784 | 0.317444 | 1.68504 | 0.0622399 | 3.12966e-05 | 2.16004e-06 | 7.68014e-07 | 2(Loss) | true |
