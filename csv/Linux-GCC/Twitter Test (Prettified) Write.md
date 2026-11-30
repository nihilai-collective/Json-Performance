
----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18951.4 | 0.0264102 | 4371.17ms | 716365 | 4890 | 443238 | 36048.9 | 0.116029 | 0.268455 | 0.725838 | 0.0964467 | 0.000177707 | 0.00540687 | 1.42908e-05 | 1(Win) | true |
| Glaze | 5208.27 | 0.122144 | 7116.08ms | 716365 | 1280 | 3.28575e+07 | 131172 | 0.223078 | 0.967987 | 2.70613 | 0.438133 | 0.000350232 | 0.0503435 | 5.96021e-05 | 2(Loss) | true |
| simdjson (reflection) | 519.622 | 0.235726 | 8312.84ms | 716365 | 320 | 3.07368e+09 | 1.31476e+06 | 0.0528951 | 9.72135 | 30.5323 | 6.82825 | 0.0695748 | 0.29235 | 0.000903485 | 3(Loss) | true |
