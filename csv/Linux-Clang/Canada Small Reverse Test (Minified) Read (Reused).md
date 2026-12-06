
----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 877.419 | 0.0488597 | 1316.31ms | 4630 | 2560 | 15477.1 | 5032.39 | 0.041309 | 5.88959 | 29.4579 | 5.75423 | 0.00085676 | 0.000134061 | 6.65665e-05 | 1(Win) | true |
| simdjson (ondemand) | 771.91 | 0.083371 | 1381.15ms | 4630 | 640 | 14555.9 | 5720.24 | 0.0196436 | 6.71977 | 32.876 | 5.73758 | 0.00192427 | 3.54347e-05 | 4.04968e-06 | 2(Loss) | true |
