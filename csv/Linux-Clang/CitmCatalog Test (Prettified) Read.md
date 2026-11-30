
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3757.32 | 0.336043 | 7632.79ms | 1151920 | 40 | 3.86134e+07 | 292378 | 0.126687 | 0.658807 | 1(Win) | true |
| Jsonifier | 3522.77 | 0.122621 | 8217.49ms | 1151920 | 320 | 4.67904e+07 | 311844 | 0.0669327 | 0.70269 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2195.49 | 0.0681273 | 6365.51ms | 1151920 | 640 | 7.43715e+07 | 500371 | 0.0277296 | 1.12757 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2188.21 | 0.162434 | 6306.96ms | 1151920 | 640 | 4.25598e+08 | 502033 | 0.0938476 | 1.13131 | 3(Tie) | true |
