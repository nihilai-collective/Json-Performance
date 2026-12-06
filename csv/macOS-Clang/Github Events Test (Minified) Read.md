
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1786.38 | 0.246589 | 3242.62ms | 53331 | 320 | 1.57728e+06 | 28471.2 | 0.326836 | 1(Win) | true |
| Glaze | 1383.09 | 0.151432 | 3844.1ms | 53331 | 4890 | 1.51637e+07 | 36773.1 | 1.29004 | 2(Loss) | true |
| Jsonifier (two-stage) | 1253.97 | 1.00295 | 3637.6ms | 53331 | 320 | 5.29536e+07 | 40559.4 | 1.71101 | 3(Loss) | true |
| simdjson (ondemand) | 836.428 | 0.104862 | 6129.82ms | 53331 | 4890 | 1.98815e+07 | 60806.6 | 0.0294519 | 4(Loss) | true |
