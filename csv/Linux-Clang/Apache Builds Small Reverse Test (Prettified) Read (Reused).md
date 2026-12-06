
----
### Apache Builds Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1863.14 | 0.0876023 | 895.665ms | 3370 | 1280 | 2922.89 | 1724.99 | 0.000679349 | 2.85512 | 11.9033 | 2.27448 | 0.00300445 | 7.09384e-05 | 2.13279e-05 | 1(Win) | true |
| simdjson (ondemand) | 1037.89 | 0.0414216 | 1030.3ms | 3370 | 2560 | 4211.63 | 3096.55 | 0.0111755 | 5.01385 | 22.7401 | 4.24956 | 0.00646455 | 5.8304e-05 | 1.03162e-05 | 2(Loss) | true |
