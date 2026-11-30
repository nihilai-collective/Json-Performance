
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1478.87 | 1.26637 | 265.027ms | 3223 | 640 | 443365 | 2078.4 | 3.20417 | 1(Win) | true |
| Jsonifier (two-stage) | 1178.56 | 1.19967 | 332.781ms | 3223 | 320 | 313248 | 2608 | 0.911854 | 2(Loss) | true |
| Glaze | 1121.87 | 0.622981 | 345.638ms | 3223 | 1280 | 372904 | 2739.8 | 1.47407 | 3(Loss) | true |
| simdjson (ondemand) | 982.995 | 0.183634 | 391.772ms | 3223 | 4890 | 161225 | 3126.86 | 2.26716 | 4(Loss) | true |
| simdjson (reflection) | 967.665 | 0.560889 | 397.56ms | 3223 | 1280 | 406288 | 3176.4 | 1.95086 | 5(Loss) | true |
