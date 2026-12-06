
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1501.5 | 0.314628 | 89.1519ms | 1313 | 40 | 275.382 | 833.95 | 0.0778816 | 1.59547 | 1(Win) | true |
| Glaze | 858.286 | 0.0593452 | 155.55ms | 1313 | 80 | 59.969 | 1458.92 | 0.0359984 | 2.83039 | 2(Loss) | true |
| simdjson (ondemand) | 323.167 | 0.170098 | 391.038ms | 1313 | 4890 | 212413 | 3874.69 | 0.454744 | 7.60393 | 3(Loss) | true |
