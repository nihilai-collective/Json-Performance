
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1484.61 | 0.66171 | 79.2176ms | 1213 | 30 | 797.545 | 779.2 | 0.00427807 | 1.60679 | 1(Win) | true |
| Glaze | 859.95 | 0.283244 | 137.12ms | 1213 | 4890 | 70991.3 | 1345.2 | 0.163658 | 2.81928 | 2(Loss) | true |
| simdjson (ondemand) | 302.697 | 0.135201 | 393.994ms | 1213 | 30 | 800.92 | 3821.67 | 0.287006 | 8.11998 | 3(Loss) | true |
