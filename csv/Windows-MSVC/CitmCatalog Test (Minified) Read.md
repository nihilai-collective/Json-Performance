
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1655.29 | 0.0328541 | 7356.82ms | 500299 | 1280 | 1.14789e+07 | 288240 | 0.0427886 | 1.83597 | 1(Win) | true |
| Jsonifier (two-stage) | 1293.7 | 0.111418 | 9406.28ms | 500299 | 160 | 2.70158e+07 | 368803 | 0.0659662 | 2.34902 | 2(Loss) | true |
| Glaze | 897.38 | 0.0834769 | 6754.86ms | 500299 | 640 | 1.26072e+08 | 531683 | 0.00952255 | 3.38683 | 3(Loss) | true |
| simdjson (ondemand) | 631.087 | 0.0534958 | 9605.31ms | 500299 | 640 | 1.04689e+08 | 756032 | 0.00448456 | 4.81591 | 4(Loss) | true |
