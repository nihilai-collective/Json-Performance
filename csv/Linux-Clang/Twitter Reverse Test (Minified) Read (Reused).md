
----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 774.512 | 0.101113 | 8929.15ms | 264040 | 320 | 3.4582e+07 | 325119 | 0.0244476 | 6.60514 | 25.5355 | 4.73989 | 0.0197155 | 0.00010853 | 6.03602e-05 | 1(Win) | true |
| simdjson (ondemand) | 289.648 | 0.0957651 | 5628.75ms | 264040 | 320 | 2.21801e+08 | 869359 | 0.0448351 | 17.3275 | 71.2496 | 12.3878 | 0.0851109 | 9.15818e-05 | 2.83693e-05 | 2(Loss) | true |
