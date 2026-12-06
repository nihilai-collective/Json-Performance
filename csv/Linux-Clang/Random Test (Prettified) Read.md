
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1723 | 0.0503051 | 5211.87ms | 728486 | 640 | 2.63317e+07 | 403215 | 0.116255 | 2.92323 | 13.5578 | 2.48179 | 0.00480482 | 0.0396361 | 1.66698e-05 | 1(Win) | true |
| simdjson (ondemand) | 1476.63 | 0.0756469 | 6090.92ms | 728486 | 640 | 8.10707e+07 | 470490 | 0.158317 | 3.4003 | 14.4045 | 2.48115 | 0.00750684 | 0.049652 | 1.4718e-05 | 2(Loss) | true |
