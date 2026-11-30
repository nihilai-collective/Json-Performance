
----
### Canada Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 766.489 | 0.0917016 | 8108.66ms | 2090234 | 30 | 1.70629e+08 | 2.60069e+06 | 0.0426346 | 6.58473 | 30.3502 | 6.26049 | 0.0278973 | 0.156233 | 0.00134931 | 1(Win) | true |
| simdjson (ondemand) | 724.355 | 0.0852547 | 8591.63ms | 2090234 | 30 | 1.65137e+08 | 2.75197e+06 | 0.145149 | 6.97373 | 34.7261 | 6.58274 | 0.0231616 | 0.180706 | 0.00144512 | 2(Loss) | true |
