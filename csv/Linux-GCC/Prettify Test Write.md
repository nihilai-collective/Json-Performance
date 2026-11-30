
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4400.91 | 0.179746 | 8194.23ms | 699405 | 40 | 2.96862e+06 | 151561 | 0.0438906 | 1.16987 | 4.78342 | 1.21772 | 0.00266605 | 0.00110655 | 6.93447e-06 | 1(Win) | true |
| Glaze | 3158.14 | 0.0369734 | 5579.82ms | 699405 | 1280 | 7.80523e+06 | 211202 | 0.300973 | 1.61164 | 6.28763 | 1.35583 | 0.00204635 | 0.00104794 | 2.74809e-05 | 2(Loss) | true |
| simdjson (ondemand) | 2454.2 | 0.0891329 | 7819.09ms | 767297 | 1280 | 9.04051e+07 | 298163 | 0.0769934 | 2.05852 | 8.02276 | 1.07886 | 0.00375294 | 0.101354 | 0.000114707 | 3(Loss) | true |
