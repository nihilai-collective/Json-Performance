
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1921.07 | 0.178136 | 765.587ms | 905 | 1280 | 819.824 | 449.267 | 0.253134 | 2.87732 | 13.8685 | 2.16243 | 0.00111878 | 0.000107044 | 9.49586e-06 | 1(Win) | true |
| Glaze | 1462.34 | 0.237127 | 781.369ms | 905 | 80 | 156.694 | 590.2 | 0.254799 | 3.69903 | 17.5934 | 2.2895 | 0.00117403 | 2.76243e-05 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 480.604 | 0.148609 | 907.433ms | 905 | 80 | 569.775 | 1795.81 | 0.000696059 | 10.7565 | 50.5039 | 9.81436 | 0.0421961 | 0.000179558 | 5.52486e-05 | 3(Loss) | true |
