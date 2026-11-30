
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1755.62 | 0.230664 | 6828.71ms | 500299 | 1280 | 5.02997e+08 | 271768 | 0.541632 | 1(Win) | true |
| Jsonifier (two-stage) | 1152.26 | 0.334695 | 5361.21ms | 500299 | 640 | 1.22925e+09 | 414077 | 0.0959011 | 2(Loss) | true |
| Glaze | 1008.7 | 0.307035 | 5962.03ms | 500299 | 640 | 1.34985e+09 | 473005 | 1.84554 | 3(Loss) | true |
| simdjson (ondemand) | 691.089 | 0.533459 | 8490.06ms | 500299 | 320 | 4.34053e+09 | 690392 | 2.51047 | 4(Loss) | true |
