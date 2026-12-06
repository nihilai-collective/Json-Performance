
----
### Random Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3480.12 | 0.0567734 | 6274.36ms | 728486 | 320 | 4.1105e+06 | 199631 | 0.0154965 | 1.44738 | 6.99688 | 1.15031 | 0.0019805 | 0.00208148 | 1.65583e-05 | 1(Win) | true |
| simdjson (ondemand) | 2828.7 | 0.0438467 | 7569.47ms | 728486 | 640 | 7.42201e+06 | 245603 | 0.10261 | 1.79339 | 7.23886 | 1.03254 | 0.00370531 | 0.00430108 | 4.55911e-05 | 2(Loss) | true |
