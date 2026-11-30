
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 934.43 | 0.133685 | 403.893ms | 3223 | 160 | 3093.95 | 3289.38 | 0.132827 | 2.62007 | 1(Win) | true |
| Jsonifier (two-stage) | 775.532 | 0.225784 | 501.849ms | 3223 | 30 | 2402.3 | 3963.33 | 0.335289 | 3.16711 | 2(Loss) | true |
| Glaze | 527.729 | 0.104084 | 684.922ms | 3223 | 160 | 5880.11 | 5824.38 | 0.161221 | 4.66864 | 3(Loss) | true |
| simdjson (ondemand) | 436.914 | 0.162111 | 798.81ms | 3223 | 80 | 10405.1 | 7035 | 0.75188 | 5.63824 | 4(Loss) | true |
