
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2334.87 | 0.0483233 | 7953.78ms | 360584 | 1280 | 6.48352e+06 | 147280 | 0.171994 | 2.16361 | 7.71732 | 1.33507 | 0.00961362 | 0.000288991 | 4.07304e-05 | 1(Win) | true |
| simdjson (ondemand) | 2241.53 | 0.107512 | 8276.05ms | 360584 | 320 | 8.70535e+06 | 153413 | 0.0105894 | 2.25032 | 8.1899 | 1.35407 | 0.00772476 | 0.000219158 | 1.05905e-05 | 2(Loss) | true |
