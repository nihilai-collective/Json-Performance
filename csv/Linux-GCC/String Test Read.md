
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 935.506 | 0.0835925 | 1152.39ms | 4215 | 640 | 8256.89 | 4296.86 | 0.115479 | 5.5335 | 25.7075 | 4.30368 | 0.0030023 | 5.15273e-05 | 1.33452e-05 | 1(Win) | true |
| Jsonifier (generic) | 914.274 | 0.0422467 | 1163.14ms | 4215 | 2560 | 8832.18 | 4396.65 | 0.091756 | 5.62212 | 22.7008 | 4.79976 | 0.00190549 | 4.48547e-05 | 7.414e-06 | 2(Loss) | true |
