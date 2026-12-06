
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1948.95 | 0.127651 | 8776.24ms | 728486 | 160 | 3.3129e+07 | 356468 | 0.10186 | 1.27019 | 1(Win) | true |
| simdjson (reflection) | 1742.71 | 0.159971 | 5294.61ms | 728486 | 80 | 3.25359e+07 | 398653 | 0.665615 | 1.42054 | 2(Loss) | true |
| Jsonifier (two-stage) | 1622.46 | 0.156114 | 5106.01ms | 728486 | 40 | 1.78745e+07 | 428200 | 0.313391 | 1.52581 | 3(Loss) | true |
| simdjson (ondemand) | 1598.03 | 0.166497 | 5510.06ms | 728486 | 30 | 1.57183e+07 | 434747 | 0.302713 | 1.54915 | 4(Loss) | true |
| Glaze | 1400.31 | 0.0797694 | 6451.23ms | 728486 | 160 | 2.50602e+07 | 496131 | 0.27474 | 1.76791 | 5(Loss) | true |
