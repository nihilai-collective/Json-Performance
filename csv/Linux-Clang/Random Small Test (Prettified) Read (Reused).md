
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3342.28 | 0.116215 | 1022.45ms | 8051 | 4890 | 34853.8 | 2297.25 | 0.229727 | 1.53645 | 6.97019 | 1.30679 | 0.00197008 | 2.72547e-05 | 4.64828e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2546.56 | 0.160045 | 1098.11ms | 8051 | 1280 | 29804.8 | 3015.06 | 0.375006 | 2.0139 | 9.29698 | 1.39337 | 0.00127585 | 2.15424e-05 | 2.23187e-06 | 2(Loss) | true |
| Glaze | 2010.06 | 0.156481 | 1179.47ms | 8051 | 640 | 22865.9 | 3819.8 | 0.0925724 | 2.54394 | 11.1189 | 2.11253 | 0.00304718 | 2.07661e-05 | 3.68743e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1462.81 | 0.103065 | 1320.82ms | 8051 | 2560 | 74918.9 | 5248.83 | 0.0674265 | 3.46422 | 13.3165 | 2.07552 | 0.00296304 | 3.96399e-05 | 8.53931e-06 | 4(Loss) | true |
