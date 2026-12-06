
----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1479.78 | 0.0691049 | 10221.3ms | 4211999 | 160 | 5.63015e+08 | 2.71451e+06 | 0.138852 | 3.41537 | 15.682 | 3.01317 | 0.0144955 | 0.0684504 | 0.0015358 | 1(Win) | true |
| simdjson (ondemand) | 1121.35 | 0.105547 | 6251.22ms | 4211999 | 80 | 1.14361e+09 | 3.58216e+06 | 0.194663 | 4.51918 | 18.8056 | 3.34322 | 0.0142376 | 0.0677115 | 0.00295199 | 2(Loss) | true |
