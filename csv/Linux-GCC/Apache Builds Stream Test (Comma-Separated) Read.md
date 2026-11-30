
----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1907.74 | 0.117376 | 8377.15ms | 4211999 | 30 | 1.83238e+08 | 2.10556e+06 | 0.0591226 | 2.64721 | 11.6717 | 2.16563 | 0.0141594 | 0.0679604 | 0.00536388 | 1(Win) | true |
| simdjson (ondemand) | 1307.03 | 0.0636722 | 5502.65ms | 4211999 | 30 | 1.14876e+08 | 3.07329e+06 | 0.0333272 | 3.86348 | 15.0679 | 3.1078 | 0.0113004 | 0.0676081 | 0.00252957 | 2(Loss) | true |
