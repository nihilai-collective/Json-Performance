
----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1679.76 | 0.0785258 | 9221.81ms | 4211999 | 80 | 2.82095e+08 | 2.39134e+06 | 0.00962497 | 3.00367 | 12.7988 | 2.30137 | 0.0146708 | 0.0684403 | 0.00262509 | 1(Win) | true |
| simdjson (ondemand) | 1307.82 | 0.0840259 | 5487.33ms | 4211999 | 80 | 5.32842e+08 | 3.07144e+06 | 0.162681 | 3.87338 | 15.6572 | 2.80327 | 0.0135063 | 0.0678562 | 0.00314602 | 2(Loss) | true |
