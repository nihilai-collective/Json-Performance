
----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16411.5 | 0.0809516 | 1534.12ms | 136037 | 1280 | 52417.5 | 7905.11 | 0.0856405 | 0.308523 | 1.29008 | 0.214251 | 0.000229533 | 3.19307e-06 | 8.26981e-07 | 1(Win) | true |
| Glaze | 5840.46 | 0.0614486 | 2978.27ms | 136076 | 2560 | 477235 | 22219.5 | 0.107379 | 0.858295 | 4.06236 | 0.682685 | 0.00143263 | 5.85897e-06 | 2.48884e-06 | 2(Loss) | true |
