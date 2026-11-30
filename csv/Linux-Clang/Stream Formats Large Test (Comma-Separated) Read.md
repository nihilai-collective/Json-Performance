
----
### Stream Formats Large Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 19965.4 | 0.0605384 | 9977.63ms | 16197085 | 320 | 7.01988e+07 | 773675 | 0.133241 | 0.252594 | 1.17451 | 0.0719474 | 7.13097e-05 | 0.015712 | 0.000244727 | 1(Win) | true |
| simdjson (ondemand) | 17014 | 0.463822 | 5826.1ms | 16197085 | 30 | 5.31968e+08 | 907885 | 0.0935256 | 0.296768 | 1.33009 | 0.0890151 | 0.000123726 | 0.0157523 | 0.000295745 | 2(Loss) | true |
