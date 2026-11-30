
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2539.8 | 0.112909 | 227.525ms | 5839 | 40 | 245.128 | 2192.5 | 0.0364747 | 0.962806 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 2213.44 | 0.137388 | 255.507ms | 5839 | 30 | 358.392 | 2515.77 | 0.0794355 | 1.10637 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2205.79 | 0.261439 | 256.743ms | 5839 | 30 | 1306.81 | 2524.5 | 0.117653 | 1.11008 | 2(Tie) | true |
| Jsonifier | 2084.8 | 0.0686166 | 273.944ms | 5839 | 40 | 134.359 | 2671 | 0.262631 | 1.17509 | 4(Loss) | true |
| Glaze | 1829.26 | 0.144842 | 307.139ms | 5839 | 4890 | 95065.3 | 3044.12 | 0.535749 | 1.3412 | 5(Loss) | true |
