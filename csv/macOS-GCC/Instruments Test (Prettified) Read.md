
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2589.59 | 0.214121 | 7075.74ms | 183677 | 4890 | 1.02583e+08 | 67643.2 | 0.991367 | 1(Win) | true |
| Jsonifier (two-stage) | 2131.83 | 0.558892 | 8263.58ms | 183677 | 320 | 6.74856e+07 | 82168 | 2.70589 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 1902.64 | 0.525051 | 5109.18ms | 183677 | 320 | 7.47736e+07 | 92065.6 | 5.96647 | -(Loss) | false |
| simdjson (reflection) | 1766.72 | 1.81169 | 5236.41ms | 183677 | 40 | 1.29063e+08 | 99148.8 | 0.394342 | 4(Loss) | true |
| simdjson (ondemand) | 1668.55 | 0.322273 | 5744.59ms | 183677 | 1280 | 1.46518e+08 | 104982 | 1.44854 | 5(Loss) | true |
