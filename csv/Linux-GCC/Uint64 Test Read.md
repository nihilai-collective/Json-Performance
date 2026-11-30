
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1760.03 | 0.283742 | 792.844ms | 1213 | 30 | 104.34 | 657.267 | 0.313448 | 2.99008 | 13.3842 | 2.28689 | 0.00170376 | 0.00010992 | 0 | 1(Win) | true |
| simdjson (reflection) | 947.871 | 0.122438 | 849.826ms | 1213 | 1280 | 2858.05 | 1220.43 | 0.133101 | 5.5074 | 26.4279 | 6.15334 | 0.000833419 | 0.000188067 | 3.92879e-05 | 2(Loss) | true |
| Glaze | 817.919 | 0.0430364 | 871.339ms | 1213 | 4890 | 1811.68 | 1414.33 | 0.230891 | 6.31438 | 23.1946 | 3.3446 | 0.00135714 | 0.000248501 | 5.98492e-05 | 3(Loss) | true |
| simdjson (ondemand) | 361.027 | 0.0478825 | 1051.61ms | 1213 | 2560 | 6026.1 | 3204.21 | 0.180757 | 14.0881 | 58.7197 | 11.8104 | 0.00363413 | 0.000213185 | 6.95589e-05 | 4(Loss) | true |
