
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 705.752 | 0.0927058 | 875.965ms | 1213 | 2560 | 5911.14 | 1639.11 | 0.0788967 | 7.45642 | 37.4815 | 6.95713 | 0.00344961 | 0.00015844 | 3.15592e-05 | 1(Win) | true |
| simdjson (ondemand) | 354.561 | 0.0426737 | 1063.62ms | 1213 | 4890 | 9479.17 | 3262.65 | 0.0873481 | 14.7472 | 59.2788 | 12.0322 | 0.0127121 | 0.000271092 | 9.79505e-05 | 2(Loss) | true |
