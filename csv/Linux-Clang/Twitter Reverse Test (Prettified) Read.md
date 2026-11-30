
----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 893.546 | 0.086001 | 10017.6ms | 360584 | 320 | 3.50539e+07 | 384848 | 0.0462184 | 5.65959 | 20.8647 | 3.87866 | 0.0205546 | 0.00163379 | 2.21602e-05 | 1(Win) | true |
| simdjson (ondemand) | 403.848 | 0.0929038 | 5423.35ms | 360584 | 320 | 2.0026e+08 | 851508 | 0.36204 | 12.4518 | 52.8657 | 9.19365 | 0.0499133 | 0.00169284 | 6.97046e-05 | 2(Loss) | true |
