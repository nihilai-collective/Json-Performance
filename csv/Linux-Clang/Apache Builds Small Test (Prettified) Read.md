
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2225.87 | 0.0542576 | 859.028ms | 3370 | 4890 | 3001.16 | 1443.87 | 0.166063 | 2.37793 | 9.09525 | 1.57982 | 0.00169698 | 5.57062e-05 | 9.8912e-06 | 1(Win) | true |
| simdjson (ondemand) | 1964.55 | 0.0902629 | 880.736ms | 3370 | 160 | 348.877 | 1635.94 | 0.293311 | 2.68923 | 9.77864 | 1.66617 | 0.00249815 | 5.74926e-05 | 3.7092e-06 | 2(Loss) | true |
