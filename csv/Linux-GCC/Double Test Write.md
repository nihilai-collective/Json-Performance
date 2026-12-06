
----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 466.551 | 0.133309 | 410.744ms | 1997 | 4890 | 144806 | 4082.06 | 0.0397605 | 5.27347 | 1(Win) | true |
| simdjson (reflection) | 330.854 | 0.100793 | 578.596ms | 1997 | 4890 | 164609 | 5756.28 | 0.154847 | 7.44843 | 2(Loss) | true |
| Glaze | 291.257 | 0.0397248 | 596.648ms | 1798 | 80 | 437.563 | 5887.26 | 0.171475 | 8.46472 | 3(Loss) | true |
