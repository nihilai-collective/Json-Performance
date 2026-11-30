
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 872.243 | 0.211026 | 855.83ms | 1213 | 160 | 1253.25 | 1326.24 | 0.129764 | 6.09471 | 30.0264 | 5.98351 | 0.00129843 | 9.27453e-05 | 2.06101e-05 | 1(Win) | true |
| simdjson (ondemand) | 368.924 | 0.117114 | 1038.24ms | 1213 | 640 | 8630.76 | 3135.63 | 0.0754363 | 13.9492 | 58.7205 | 11.8104 | 0.00398547 | 0.000188067 | 6.0542e-05 | 2(Loss) | true |
