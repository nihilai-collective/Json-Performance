
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1528.2 | 0.148113 | 800.297ms | 1213 | 4890 | 6146.93 | 756.975 | 0.0484883 | 3.49762 | 17.1253 | 2.9258 | 0.00244708 | 0.000239397 | 7.38422e-05 | 1(Win) | true |
| Glaze | 982.757 | 0.121978 | 847.864ms | 1213 | 4890 | 10081 | 1177.1 | 0.334118 | 5.32366 | 26.8368 | 3.83512 | 0.00331379 | 0.000282387 | 9.71075e-05 | 2(Loss) | true |
| simdjson (ondemand) | 345.892 | 0.0606075 | 1066.35ms | 1213 | 4890 | 20091.1 | 3344.42 | 0.0148522 | 14.799 | 59.2787 | 12.0322 | 0.011183 | 0.000296717 | 7.0639e-05 | 3(Loss) | true |
