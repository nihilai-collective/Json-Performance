
----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1391.21 | 0.0825164 | 808.182ms | 1213 | 2560 | 1205.19 | 831.511 | 0.726346 | 3.76851 | 14.8252 | 2.615 | 0.00165267 | 0.000156508 | 3.22032e-05 | 1(Win) | true |
| simdjson (reflection) | 313.459 | 0.0500693 | 1104.33ms | 1213 | 2560 | 8740.68 | 3690.46 | 0.0237888 | 16.0749 | 74.9959 | 16.338 | 0.0168507 | 0.000253117 | 3.9932e-05 | 2(Loss) | true |
| Glaze | 268.265 | 0.0582346 | 1165.93ms | 1213 | 1280 | 8071.7 | 4312.17 | 0.166976 | 18.9346 | 87.0684 | 18.3512 | 0.0295117 | 0.000213829 | 7.21352e-05 | 3(Loss) | true |
