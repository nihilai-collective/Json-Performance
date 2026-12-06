
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1499.43 | 0.0868379 | 7530.23ms | 461466 | 1280 | 8.31485e+07 | 293503 | 0.0628604 | 1.65094 | 1(Win) | true |
| Jsonifier (two-stage) | 1405.59 | 0.232503 | 8145.94ms | 461466 | 40 | 2.11974e+07 | 313099 | 0.0902951 | 1.76118 | 2(Loss) | true |
| simdjson (ondemand) | 1117.27 | 0.0991755 | 5100.81ms | 461466 | 320 | 4.88344e+07 | 393898 | 0.214138 | 2.21574 | 3(Loss) | true |
| simdjson (reflection) | 1099.28 | 0.126462 | 5100.92ms | 461466 | 80 | 2.05056e+07 | 400341 | 0.0895789 | 2.252 | 4(Loss) | true |
| Glaze | 1065.25 | 0.0502056 | 5294.35ms | 461466 | 640 | 2.75336e+07 | 413133 | 0.253273 | 2.32395 | 5(Loss) | true |
