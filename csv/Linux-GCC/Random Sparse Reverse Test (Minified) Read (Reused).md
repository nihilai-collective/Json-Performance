
----
### Random Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2249.55 | 0.0329581 | 5107.67ms | 409725 | 320 | 1.04874e+06 | 173699 | 0.0718687 | 2.24693 | 11.1502 | 2.09955 | 0.00767421 | 0.000395326 | 2.12719e-05 | 1(Win) | true |
| simdjson (ondemand) | 1585.94 | 0.0122585 | 6932.01ms | 409725 | 1280 | 1.1676e+06 | 246380 | 0.0250161 | 3.18713 | 13.6976 | 2.43183 | 0.0101676 | 0.00125791 | 8.3688e-06 | 2(Loss) | true |
