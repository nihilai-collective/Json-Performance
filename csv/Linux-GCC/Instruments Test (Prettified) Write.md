
----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 25552.1 | 0.036588 | 1539.73ms | 213963 | 640 | 5463.63 | 7985.68 | 0.0511201 | 0.198806 | 0.631824 | 0.0759244 | 2.85169e-05 | 2.68738e-06 | 1.35099e-06 | 1(Win) | true |
| Glaze | 5437.89 | 0.0778209 | 4497.25ms | 213963 | 2560 | 2.18297e+06 | 37523.9 | 0.0151235 | 0.916953 | 3.5944 | 0.575361 | 0.00054037 | 1.90837e-05 | 1.46893e-05 | 2(Loss) | true |
| simdjson (reflection) | 457.981 | 0.236734 | 5766.4ms | 213963 | 640 | 7.12006e+08 | 445545 | 0.00634787 | 10.9005 | 41.5543 | 8.42142 | 0.0403329 | 0.208752 | 0.000564598 | 3(Loss) | true |
