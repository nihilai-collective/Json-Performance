
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1378.35 | 0.317942 | 293.832ms | 4215 | 2560 | 220097 | 2916.35 | 0.0950694 | 1.77905 | 1(Win) | true |
| Glaze | 909.513 | 0.350931 | 442.303ms | 4215 | 2560 | 615829 | 4419.66 | 0.0365069 | 2.705 | 2(Loss) | true |
| simdjson (ondemand) | 744.925 | 0.685432 | 541.559ms | 4215 | 320 | 437774 | 5396.17 | 0.227133 | 3.30659 | 3(Loss) | true |
