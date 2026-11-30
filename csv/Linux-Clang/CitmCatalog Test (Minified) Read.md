
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2194.24 | 0.326168 | 5735.5ms | 500299 | 160 | 8.04808e+07 | 217443 | 0.273143 | 1.12806 | 1(Win) | true |
| Jsonifier (two-stage) | 1804.53 | 0.315326 | 6784.29ms | 500299 | 30 | 2.08531e+07 | 264402 | 0.331597 | 1.3717 | 2(Loss) | true |
| Glaze | 1513.4 | 0.170749 | 8265.68ms | 500299 | 320 | 9.27302e+07 | 315266 | 0.30392 | 1.63569 | 3(Loss) | true |
| simdjson (ondemand) | 1014.1 | 0.19494 | 6007.62ms | 500299 | 80 | 6.7296e+07 | 470489 | 0.0302864 | 2.4411 | 4(Loss) | true |
