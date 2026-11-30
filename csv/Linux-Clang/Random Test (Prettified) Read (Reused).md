
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2562.06 | 0.167503 | 8929.36ms | 728486 | 1280 | 2.64071e+08 | 271164 | 0.0796742 | 0.966217 | 1(Win) | true |
| Jsonifier (two-stage) | 2266.92 | 0.294451 | 9849.87ms | 728486 | 40 | 3.25731e+07 | 306468 | 0.148652 | 1.09203 | 2(Loss) | true |
| Glaze | 1585.7 | 0.198405 | 6504.47ms | 728486 | 80 | 6.04501e+07 | 438128 | 0.0815982 | 1.56121 | 3(Loss) | true |
| simdjson (ondemand) | 1468.26 | 0.130793 | 6841.23ms | 728486 | 160 | 6.12807e+07 | 473170 | 0.92508 | 1.68608 | 4(Loss) | true |
