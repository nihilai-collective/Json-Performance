
----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15069 | 0.251317 | 790.552ms | 9249 | 4890 | 10582.2 | 585.344 | 0.113512 | 0.358103 | 1.27106 | 0.21159 | 0.000108474 | 1.08562e-05 | 1.19396e-06 | 1(Win) | true |
| Glaze | 2928.78 | 0.252047 | 1042.7ms | 9249 | 1280 | 73754.7 | 3011.68 | 0.232449 | 1.74819 | 3.62256 | 0.590443 | 0.000349024 | 2.18774e-05 | 3.88556e-06 | 2(Loss) | true |
