
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3635.02 | 0.042491 | 5582.2ms | 183677 | 640 | 268330 | 48189 | 0.19421 | 1.3826 | 6.18295 | 1.19964 | 0.00171019 | 1.26581e-05 | 7.97085e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3096.92 | 0.0230886 | 6413.39ms | 183677 | 640 | 109150 | 56561.9 | 0.0725558 | 1.63201 | 7.3464 | 1.21531 | 0.00169532 | 1.4436e-05 | 1.0055e-05 | 2(Loss) | true |
| simdjson (reflection) | 2781.36 | 0.0547738 | 7105.28ms | 183677 | 160 | 190397 | 62979.2 | 0.018832 | 1.8178 | 8.10494 | 1.11203 | 0.00104337 | 6.94153e-06 | 2.82425e-06 | 3(Loss) | true |
| Glaze | 2589.25 | 0.016747 | 7524.58ms | 183677 | 4890 | 627694 | 67652.2 | 0.137607 | 1.94561 | 8.75353 | 1.71473 | 0.00316801 | 2.82293e-05 | 2.01763e-05 | 4(Loss) | true |
| simdjson (ondemand) | 2390.96 | 0.0275682 | 8099.16ms | 183677 | 2560 | 1.04429e+06 | 73262.6 | 0.0791195 | 2.11309 | 9.24797 | 1.49818 | 0.00163224 | 6.69824e-05 | 5.03176e-05 | 5(Loss) | true |
