
----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2958.04 | 0.131943 | 770.295ms | 1313 | 4890 | 1525.47 | 423.312 | 0.0735986 | 1.87263 | 8.66565 | 0.897944 | 0.00076473 | 9.14249e-05 | 3.09941e-05 | 1(Win) | true |
| simdjson (reflection) | 2853.57 | 0.149193 | 785.012ms | 1313 | 320 | 137.152 | 438.809 | 0.0106812 | 1.93866 | 8.97411 | 1.03275 | 0.000761615 | 3.80807e-05 | 2.38005e-06 | 2(Loss) | true |
| Glaze | 1034.42 | 0.0978478 | 867.04ms | 1313 | 1280 | 1795.76 | 1210.51 | 0.00367886 | 5.04925 | 19.3252 | 2.52399 | 0.0011335 | 7.67565e-05 | 1.42803e-05 | 3(Loss) | true |
