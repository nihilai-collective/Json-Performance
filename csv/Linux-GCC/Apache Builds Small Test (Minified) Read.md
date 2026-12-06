
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1982.82 | 0.052805 | 847.508ms | 2632 | 4890 | 2185.06 | 1265.91 | 0.0345114 | 2.65952 | 10.6683 | 1.91261 | 0.00155122 | 8.02612e-05 | 1.84919e-05 | 1(Win) | true |
| simdjson (ondemand) | 1562.03 | 0.220434 | 880.819ms | 2632 | 640 | 8030.29 | 1606.93 | 0.0357953 | 3.31071 | 11.5855 | 2.15388 | 0.00139924 | 6.58957e-05 | 1.7216e-05 | 2(Loss) | true |
