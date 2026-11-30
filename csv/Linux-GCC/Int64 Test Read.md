
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2618.28 | 0.231156 | 754.828ms | 1313 | 1280 | 1564.29 | 478.243 | 0.408918 | 2.12641 | 9.85225 | 2.49277 | 0.000838966 | 0.000123762 | 1.36853e-05 | 1(Win) | true |
| simdjson (stage-1) | 1226.74 | 0.0643112 | 810.396ms | 1313 | 640 | 275.791 | 1020.74 | 0.246292 | 4.37491 | 24.92 | 5.68926 | 0.000762805 | 9.52018e-05 | 2.38005e-06 | 2(Loss) | true |
