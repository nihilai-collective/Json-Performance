
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 827.469 | 0.11604 | 6587.66ms | 1834197 | 40 | 2.40694e+08 | 2.11395e+06 | 0.241208 | 6.09095 | 24.8926 | 5.2043 | 0.0267569 | 0.0821469 | 0.000279795 | 1(Win) | true |
| Jsonifier (two-stage) | 722.82 | 0.100817 | 7535.87ms | 1834197 | 80 | 4.76196e+08 | 2.42e+06 | 0.0947471 | 6.94606 | 30.3969 | 6.0675 | 0.0363401 | 0.145361 | 0.000372431 | 2(Loss) | true |
| Glaze | 687.933 | 0.222056 | 7940.07ms | 1834197 | 40 | 1.27522e+09 | 2.54273e+06 | 0.0503277 | 7.26181 | 31.9796 | 6.48943 | 0.0352391 | 0.081963 | 0.000240105 | 3(Loss) | true |
| simdjson (ondemand) | 585.195 | 0.164966 | 9316.61ms | 1834197 | 30 | 7.29458e+08 | 2.98913e+06 | 0.339493 | 8.52253 | 36.8349 | 6.22554 | 0.0415955 | 0.147059 | 0.000485262 | 4(Loss) | true |
