
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 801.793 | 0.0419094 | 1268.88ms | 4630 | 2560 | 13636.4 | 5507.05 | 0.0113859 | 6.42608 | 30.5192 | 6.07581 | 0.00181923 | 6.95194e-05 | 2.37918e-05 | 1(Win) | true |
| simdjson (ondemand) | 744.27 | 0.0310487 | 1315.63ms | 4630 | 4890 | 16592 | 5932.68 | 0.096757 | 6.95309 | 32.7374 | 5.75983 | 0.00203558 | 8.15787e-05 | 2.15541e-05 | 2(Loss) | true |
