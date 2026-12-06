
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1893.31 | 0.0476448 | 7001.23ms | 124597 | 320 | 286124 | 62760.6 | 0.117838 | 2.66966 | 11.9633 | 2.18042 | 0.0068395 | 9.90694e-06 | 6.19497e-06 | 1(Win) | true |
| simdjson (ondemand) | 1621.48 | 0.0313149 | 8090.7ms | 124597 | 1280 | 674066 | 73281.7 | 0.0441333 | 3.14246 | 12.3955 | 2.3838 | 0.00844784 | 8.46479e-06 | 5.19174e-06 | 2(Loss) | true |
