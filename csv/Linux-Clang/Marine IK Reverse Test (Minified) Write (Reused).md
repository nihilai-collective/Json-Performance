
----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1697.19 | 0.120878 | 6847.95ms | 1922245 | 80 | 1.36379e+08 | 1.08014e+06 | 0.143449 | 2.95181 | 11.6805 | 1.3154 | 0.00420912 | 0.0566593 | 5.25752e-05 | 1(Win) | true |
| Glaze | 645.639 | 0.144231 | 8447.1ms | 1833577 | 160 | 2.4415e+09 | 2.70838e+06 | 0.262984 | 7.86231 | 16.0113 | 0.996381 | 0.00115226 | 0.0489566 | 0.000624384 | 2(Loss) | true |
