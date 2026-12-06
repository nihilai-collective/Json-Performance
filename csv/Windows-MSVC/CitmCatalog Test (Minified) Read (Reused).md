
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1756.31 | 0.2116 | 8219.54ms | 500299 | 160 | 5.28694e+07 | 271661 | 0.647329 | 1.40949 | 1(Win) | true |
| Jsonifier (two-stage) | 1213.82 | 0.300383 | 5689.88ms | 500299 | 160 | 2.23059e+08 | 393074 | 0.998066 | 2.03948 | 2(Loss) | true |
| Glaze | 653.89 | 0.495348 | 9712.7ms | 500299 | 40 | 5.22555e+08 | 729668 | 0.351275 | 3.78615 | 3(Loss) | true |
| simdjson (ondemand) | 491.086 | 0.362432 | 6252.08ms | 500299 | 30 | 3.7198e+08 | 971567 | 0.020924 | 5.04142 | 4(Loss) | true |
