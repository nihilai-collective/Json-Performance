
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1514.24 | 0.0944986 | 9165.18ms | 500299 | 1280 | 1.13483e+08 | 315091 | 0.376469 | 1.63485 | 1(Win) | true |
| Jsonifier (two-stage) | 1226.84 | 0.288818 | 5534.81ms | 500299 | 160 | 2.0186e+08 | 388902 | 0.309528 | 2.01782 | 2(Loss) | true |
| Glaze | 742.756 | 0.126675 | 8998.28ms | 500299 | 320 | 2.11886e+08 | 642368 | 0.195314 | 3.3331 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 543.927 | 0.228288 | 6005.51ms | 500299 | 80 | 3.20801e+08 | 877181 | 4.35167 | 4.55149 | -(Loss) | false |
