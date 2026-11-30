
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1119.17 | 0.582521 | 294.39ms | 3223 | 2560 | 655226 | 2746.4 | 1.69661 | 1(Win) | true |
| Jsonifier (two-stage) | 915.007 | 0.548826 | 361.604ms | 3223 | 2560 | 870125 | 3359.2 | 2.49057 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 755.727 | 0.508757 | 414.033ms | 3223 | 1280 | 548053 | 4067.2 | 0.264836 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 726.206 | 3.19963 | 393.365ms | 3223 | 30 | 550201 | 4232.53 | 1.5873 | 3(Tie) | true |
| simdjson (reflection) | 668.485 | 0.586365 | 399.048ms | 3223 | 640 | 465216 | 4598 | 2.52408 | 5(Loss) | true |
