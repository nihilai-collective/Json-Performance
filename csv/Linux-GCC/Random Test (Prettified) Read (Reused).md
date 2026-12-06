
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2792.2 | 0.200864 | 8490.52ms | 728486 | 40 | 9.99107e+06 | 248814 | 0.13435 | 0.88657 | 1(Win) | true |
| Jsonifier (two-stage) | 2373.46 | 0.204169 | 9204.18ms | 728486 | 40 | 1.42863e+07 | 292711 | 0.655402 | 1.043 | 2(Loss) | true |
| simdjson (reflection) | 2108 | 0.18379 | 9833.23ms | 728486 | 40 | 1.46759e+07 | 329572 | 0.0451746 | 1.17435 | 3(Loss) | true |
| simdjson (ondemand) | 2082.85 | 0.0976641 | 5043.53ms | 728486 | 320 | 3.39583e+07 | 333552 | 0.115037 | 1.18854 | 4(Loss) | true |
| Glaze | 1536.96 | 0.150134 | 6500.49ms | 728486 | 40 | 1.84221e+07 | 452022 | 1.24301 | 1.61071 | 5(Loss) | true |
