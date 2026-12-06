
----
### Apache Builds Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1795.87 | 0.147672 | 8768.59ms | 4211999 | 40 | 4.36401e+08 | 2.23673e+06 | 0.380417 | 2.80292 | 12.587 | 2.21057 | 0.0140527 | 0.0682142 | 0.00197412 | 1(Win) | true |
| simdjson (ondemand) | 1281.62 | 0.0695565 | 5601.23ms | 4211999 | 30 | 1.42579e+08 | 3.13422e+06 | 0.164963 | 3.94343 | 15.1051 | 3.12718 | 0.0111326 | 0.070013 | 0.00219371 | 2(Loss) | true |
