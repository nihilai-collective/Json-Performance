
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1735.96 | 0.330898 | 7592.68ms | 264040 | 40 | 9.21529e+06 | 145054 | 0.0476032 | 2.90533 | 10.4036 | 1.87694 | 0.0115379 | 0.000348243 | 7.71663e-05 | 1(Win) | true |
| simdjson (ondemand) | 1582.11 | 0.116348 | 8369.09ms | 264040 | 640 | 2.19463e+07 | 159160 | 0.00835962 | 3.18554 | 11.2436 | 1.83649 | 0.0130268 | 0.000342343 | 0.000100577 | 2(Loss) | true |
