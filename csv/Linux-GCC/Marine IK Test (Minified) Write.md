
----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1795.95 | 0.0362792 | 6489.83ms | 1922245 | 320 | 4.3883e+07 | 1.02074e+06 | 0.0382636 | 2.80264 | 11.1515 | 1.56313 | 0.00548811 | 0.0601442 | 7.47693e-05 | 1(Win) | true |
| simdjson (reflection) | 1332.29 | 0.104857 | 8737.5ms | 1922245 | 30 | 6.245e+07 | 1.37597e+06 | 0.0145452 | 3.78377 | 13.6344 | 1.13441 | 0.00953439 | 0.0523282 | 0.000187732 | 2(Loss) | true |
| Glaze | 962.955 | 0.395376 | 5696.63ms | 1833577 | 80 | 4.12379e+09 | 1.81591e+06 | 0.385726 | 5.21049 | 16.0436 | 1.0529 | 0.00100061 | 0.0769275 | 0.000150907 | 3(Loss) | true |
