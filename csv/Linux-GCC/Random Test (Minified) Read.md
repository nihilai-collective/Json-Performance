
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1263.88 | 0.0655714 | 9074.16ms | 461466 | 320 | 1.66819e+07 | 348204 | 0.00152118 | 3.99531 | 19.6627 | 3.68918 | 0.00562432 | 0.0344145 | 5.84821e-05 | 1(Win) | true |
| simdjson (ondemand) | 1021 | 0.113305 | 5571.49ms | 461466 | 640 | 1.52653e+08 | 431036 | 0.111675 | 4.91679 | 20.9263 | 3.88658 | 0.010094 | 0.0542741 | 1.77085e-05 | 2(Loss) | true |
