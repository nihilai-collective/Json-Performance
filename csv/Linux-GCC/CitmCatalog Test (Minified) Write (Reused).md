
----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 9238.77 | 0.283749 | 5193.18ms | 500299 | 320 | 6.87147e+06 | 51643.5 | 0.0152767 | 0.267787 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 9203.85 | 0.13161 | 5227.31ms | 500299 | 1280 | 5.95811e+06 | 51839.4 | 0.177679 | 0.268827 | 1(Tie) | true |
| Glaze | 3805.04 | 0.090121 | 6564.64ms | 500299 | 2560 | 3.26913e+07 | 125392 | 0.439811 | 0.650504 | 3(Loss) | true |
