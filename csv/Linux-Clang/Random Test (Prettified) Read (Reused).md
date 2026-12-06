
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2197.89 | 0.0277876 | 9903.78ms | 728486 | 1280 | 9.87515e+06 | 316093 | 0.256043 | 2.30298 | 11.0445 | 1.91499 | 0.0036545 | 0.0231579 | 9.37196e-06 | 1(Win) | true |
| simdjson (ondemand) | 1803.99 | 0.0848506 | 5810.18ms | 728486 | 640 | 6.83382e+07 | 385112 | 0.148236 | 2.79271 | 11.8979 | 1.91604 | 0.00670178 | 0.0295397 | 6.04636e-06 | 2(Loss) | true |
