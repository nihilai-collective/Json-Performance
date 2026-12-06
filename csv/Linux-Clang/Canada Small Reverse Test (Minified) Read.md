
----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 753.999 | 0.14936 | 1299.17ms | 4630 | 40 | 3060.21 | 5856.12 | 0.0422456 | 6.75385 | 33.1296 | 6.63434 | 0.00261879 | 0.00011879 | 2.69978e-05 | 1(Win) | true |
| simdjson (ondemand) | 660.871 | 0.110421 | 1382.51ms | 4630 | 80 | 4354.36 | 6681.35 | 0.0228299 | 7.84396 | 37.3413 | 6.77279 | 0.00408747 | 0.000145788 | 7.5594e-05 | 2(Loss) | true |
