
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2803.99 | 0.0557153 | 835.692ms | 3370 | 1280 | 521.995 | 1146.18 | 0.22804 | 1.89662 | 7.62938 | 1.23917 | 0.00107289 | 4.72923e-05 | 9.273e-07 | 1(Win) | true |
| simdjson (ondemand) | 2414.48 | 0.0885103 | 859.678ms | 3370 | 1280 | 1776.68 | 1331.08 | 0.211388 | 2.19825 | 8.42166 | 1.3546 | 0.000697561 | 4.40467e-05 | 4.86832e-06 | 2(Loss) | true |
