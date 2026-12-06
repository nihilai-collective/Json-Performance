
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2418.59 | 0.173982 | 6652.22ms | 631514 | 320 | 6.00623e+07 | 249013 | 0.925602 | 1(Win) | true |
| Jsonifier (two-stage) | 2114.86 | 0.110511 | 7260.98ms | 631514 | 320 | 3.16933e+07 | 284775 | 0.294994 | 2(Loss) | true |
| Glaze | 1993.54 | 0.0928911 | 7924.48ms | 631514 | 640 | 5.04017e+07 | 302105 | 0.208175 | 3(Loss) | true |
| simdjson (reflection) | 1672.82 | 0.235399 | 9373.49ms | 631514 | 40 | 2.87301e+07 | 360026 | 0.150282 | 4(Loss) | true |
| simdjson (ondemand) | 1361.15 | 0.101771 | 5705.2ms | 631514 | 320 | 6.48857e+07 | 442462 | 0.1318 | 5(Loss) | true |
