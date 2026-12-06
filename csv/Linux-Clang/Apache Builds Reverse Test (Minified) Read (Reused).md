
----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1501.03 | 0.0240178 | 7979.64ms | 94653 | 2560 | 534070 | 60137.5 | 0.0155605 | 3.36909 | 17.0614 | 3.38656 | 0.00653214 | 7.85765e-06 | 3.04154e-06 | 1(Win) | true |
| simdjson (ondemand) | 841.332 | 0.0269141 | 6508.94ms | 94653 | 2560 | 2.13468e+06 | 107292 | 0.0772556 | 6.03337 | 31.3757 | 6.19774 | 0.0113989 | 1.87651e-05 | 1.26036e-05 | 2(Loss) | true |
