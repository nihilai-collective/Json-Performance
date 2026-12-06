
----
### Apache Builds Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1546.58 | 0.0432522 | 922.021ms | 3370 | 4890 | 3950.41 | 2078.06 | 0.159136 | 3.41056 | 13.3703 | 2.61602 | 0.00533645 | 8.60473e-05 | 2.47583e-05 | 1(Win) | true |
| simdjson (ondemand) | 945.241 | 0.0402641 | 1053.45ms | 3370 | 4890 | 9164.74 | 3400.07 | 0.169708 | 5.51446 | 24.0982 | 4.56202 | 0.00791763 | 8.44696e-05 | 1.84474e-05 | 2(Loss) | true |
