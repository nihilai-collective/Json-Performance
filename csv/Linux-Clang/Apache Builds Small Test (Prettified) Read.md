
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3032.47 | 0.133309 | 841.773ms | 3370 | 4890 | 9761.03 | 1059.82 | 0.19631 | 1.72734 | 6.76766 | 1.33383 | 0.000622963 | 4.95167e-05 | 1.4321e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2463.88 | 0.116411 | 871.228ms | 3370 | 4890 | 11275 | 1304.4 | 0.336279 | 2.09595 | 8.60208 | 1.38368 | 0.000639408 | 5.90438e-05 | 1.40176e-05 | 2(Loss) | true |
| Glaze | 2057.57 | 0.13017 | 912.624ms | 3370 | 2560 | 10583 | 1561.98 | 0.0940196 | 2.52015 | 10.7682 | 2.06172 | 0.00176581 | 6.78088e-05 | 2.83986e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1712.34 | 0.207021 | 933.104ms | 3370 | 1280 | 19325.1 | 1876.9 | 0.00137359 | 3.00949 | 10.5125 | 1.7724 | 0.00370456 | 5.4247e-05 | 9.273e-06 | 4(Loss) | true |
