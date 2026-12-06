
----
### Random Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1227.59 | 0.0545187 | 7281.55ms | 728486 | 160 | 1.52316e+07 | 565936 | 0.0378454 | 4.11237 | 19.2147 | 3.73678 | 0.00706342 | 0.0389563 | 1.61808e-05 | 1(Win) | true |
| simdjson (ondemand) | 753.052 | 0.266801 | 5885.08ms | 728486 | 40 | 2.42341e+08 | 922563 | 0.101565 | 6.70154 | 28.7162 | 5.61187 | 0.0195895 | 0.0612687 | 4.03577e-05 | 2(Loss) | true |
