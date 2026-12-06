
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2346.24 | 0.200842 | 868.653ms | 3370 | 30 | 227.062 | 1369.8 | 0.131234 | 2.21997 | 8.93472 | 1.52077 | 0.000969337 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1952.98 | 0.0485375 | 886ms | 3370 | 2560 | 1633.28 | 1645.63 | 0.100402 | 2.66183 | 9.3669 | 1.69884 | 0.00226168 | 5.50584e-05 | 1.4605e-05 | 2(Loss) | true |
