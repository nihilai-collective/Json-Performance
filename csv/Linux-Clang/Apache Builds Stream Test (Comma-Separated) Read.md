
----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1687.46 | 0.0786433 | 9214.94ms | 4211999 | 160 | 5.60726e+08 | 2.38042e+06 | 0.0851674 | 2.98846 | 12.3888 | 2.2689 | 0.0151773 | 0.0678788 | 0.00256581 | 1(Win) | true |
| simdjson (ondemand) | 1345.4 | 0.0995063 | 5363.93ms | 4211999 | 80 | 7.06101e+08 | 2.98564e+06 | 0.0211067 | 3.75331 | 15.6036 | 2.79729 | 0.0115365 | 0.068894 | 0.0065776 | 2(Loss) | true |
