
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2798.97 | 0.342378 | 5085.37ms | 1151920 | 640 | 1.15569e+09 | 392486 | 1.95529 | 1(Win) | true |
| Jsonifier (two-stage) | 2417.36 | 0.275762 | 5881.31ms | 1151920 | 640 | 1.0051e+09 | 454445 | 1.21226 | 2(Loss) | true |
| Glaze | 2013.52 | 0.244632 | 7171.6ms | 1151920 | 30 | 5.34419e+07 | 545590 | 0.146104 | 3(Loss) | true |
| simdjson (ondemand) | 1725.69 | 0.248391 | 8443.42ms | 1151920 | 320 | 8.00097e+08 | 636591 | 0.124501 | 4(Loss) | true |
