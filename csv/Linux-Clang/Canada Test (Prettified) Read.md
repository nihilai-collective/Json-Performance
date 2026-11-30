
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1911.77 | 0.0519594 | 8085.46ms | 5212421 | 160 | 2.92048e+08 | 2.60018e+06 | 0.14678 | 2.63858 | 12.7071 | 2.40624 | 0.0103811 | 0.061638 | 0.00399141 | 1(Win) | true |
| simdjson (ondemand) | 1756.94 | 0.0669449 | 8839.9ms | 5212421 | 160 | 5.74007e+08 | 2.82932e+06 | 0.0903782 | 2.86749 | 13.4527 | 2.29809 | 0.0103604 | 0.0621894 | 0.00152305 | 2(Loss) | true |
