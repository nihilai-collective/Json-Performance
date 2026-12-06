
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15028.1 | 0.054979 | 5339.38ms | 728486 | 4890 | 3.1589e+06 | 46229.2 | 0.134566 | 0.33933 | 1.87898 | 0.114693 | 8.16692e-05 | 5.50123e-06 | 6.31896e-07 | 1(Win) | true |
| simdjson (stage-1) | 13712 | 0.12927 | 5747.71ms | 728486 | 640 | 2.74548e+06 | 50666.6 | 0.00159743 | 0.373352 | 1.7744 | 0.0748856 | 5.55669e-05 | 1.22128e-05 | 5.34284e-06 | 2(Loss) | true |
