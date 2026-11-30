
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2187.74 | 0.168206 | 878.294ms | 3370 | 640 | 3907.79 | 1469.04 | 0.0156377 | 2.41712 | 8.93917 | 1.58249 | 0.00165848 | 8.43843e-05 | 4.59013e-05 | 1(Win) | true |
| simdjson (ondemand) | 1920.72 | 0.172085 | 892.763ms | 3370 | 640 | 5306.4 | 1673.27 | 0.115471 | 2.74293 | 9.80445 | 1.67626 | 0.00351447 | 5.5638e-05 | 1.99369e-05 | 2(Loss) | true |
