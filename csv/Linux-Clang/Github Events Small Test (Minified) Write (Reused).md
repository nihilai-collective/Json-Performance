
----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13185.8 | 0.401997 | 747.116ms | 1996 | 80 | 26.9429 | 144.363 | 0.0779896 | 0.494383 | 1.38377 | 0.195391 | 0.000501002 | 1.25251e-05 | 0 | 1(Win) | true |
| Glaze | 4111.05 | 0.239331 | 776.901ms | 1996 | 2560 | 3143.79 | 463.029 | 0.655894 | 1.33772 | 3.25601 | 0.480461 | 0.000505307 | 4.26635e-05 | 1.15465e-05 | 2(Loss) | true |
