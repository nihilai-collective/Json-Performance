
----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 784.37 | 0.122536 | 8218.37ms | 500299 | 40 | 2.2223e+07 | 608287 | 0.0179073 | 6.45714 | 33.4778 | 6.92516 | 0.0145961 | 0.0085241 | 4.1825e-05 | 1(Win) | true |
| simdjson (ondemand) | 444.335 | 0.102592 | 7047.34ms | 500299 | 80 | 9.70864e+07 | 1.07379e+06 | 0.20428 | 11.4482 | 62.4238 | 12.8601 | 0.0283543 | 0.00846012 | 2.1712e-05 | 2(Loss) | true |
