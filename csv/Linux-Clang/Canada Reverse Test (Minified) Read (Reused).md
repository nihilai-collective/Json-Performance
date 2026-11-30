
----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 912.802 | 0.0897307 | 8023.29ms | 2090234 | 30 | 1.15197e+08 | 2.18383e+06 | 0.176243 | 5.53183 | 27.389 | 5.21376 | 0.0265453 | 0.130267 | 0.000559395 | 1(Win) | true |
| simdjson (ondemand) | 796.532 | 0.0856087 | 8973.57ms | 2090234 | 80 | 3.67206e+08 | 2.5026e+06 | 0.00144597 | 6.3239 | 30.747 | 5.32037 | 0.0222686 | 0.156606 | 0.00109238 | 2(Loss) | true |
