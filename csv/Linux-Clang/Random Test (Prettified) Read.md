
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1899.88 | 0.241718 | 9344.81ms | 728486 | 160 | 1.25005e+08 | 365675 | 0.518708 | 1.30295 | 1(Win) | true |
| Jsonifier (two-stage) | 1687.02 | 0.145439 | 5202.63ms | 728486 | 320 | 1.14792e+08 | 411814 | 0.270882 | 1.4674 | 2(Loss) | true |
| Glaze | 1294.24 | 0.137479 | 6739.03ms | 728486 | 160 | 8.71378e+07 | 536794 | 0.338186 | 1.91276 | 3(Loss) | true |
| simdjson (ondemand) | 1138.97 | 0.183635 | 7737.8ms | 728486 | 320 | 4.01496e+08 | 609972 | 0.455076 | 2.17355 | 4(Loss) | true |
