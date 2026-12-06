
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2102.51 | 0.866582 | 5128.57ms | 728486 | 80 | 6.55955e+08 | 330432 | 3.91179 | 1(Win) | true |
| Jsonifier (two-stage) | 1784.92 | 0.100957 | 5956.42ms | 728486 | 160 | 2.47057e+07 | 389226 | 0.0346385 | 2(Loss) | true |
| Glaze | 1420.72 | 0.216294 | 7227.03ms | 728486 | 30 | 3.3561e+07 | 489003 | 0.02529 | 3(Loss) | true |
| simdjson (ondemand) | 1128.24 | 0.101607 | 8853.98ms | 728486 | 80 | 3.13169e+07 | 615772 | 0.305863 | 4(Loss) | true |
