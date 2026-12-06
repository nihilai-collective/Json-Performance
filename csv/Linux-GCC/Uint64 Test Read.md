
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1707.68 | 0.0991902 | 70.7579ms | 1213 | 80 | 36.1188 | 677.413 | 0.12348 | 1.3987 | 1(Win) | true |
| simdjson (reflection) | 1043.11 | 0.0957022 | 113.152ms | 1213 | 30 | 33.7931 | 1109 | 0.15006 | 2.32468 | 2(Loss) | true |
| Glaze | 973.257 | 0.123414 | 123.347ms | 1213 | 160 | 344.28 | 1188.59 | 0.0468209 | 2.48002 | 3(Loss) | true |
| simdjson (ondemand) | 324.117 | 0.0618157 | 359.14ms | 1213 | 80 | 389.408 | 3569.1 | 0.0420451 | 7.5855 | 4(Loss) | true |
