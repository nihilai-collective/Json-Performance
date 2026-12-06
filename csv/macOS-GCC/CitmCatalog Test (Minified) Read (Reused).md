
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2792.17 | 0.27289 | 5543.01ms | 500299 | 320 | 6.95824e+07 | 170878 | 0.657638 | 1(Win) | true |
| Glaze | 1602.85 | 0.279431 | 9206.6ms | 500299 | 40 | 2.76746e+07 | 297670 | 0.0839215 | 2(Loss) | true |
| Jsonifier (two-stage) | 1548.29 | 0.692622 | 8697.39ms | 500299 | 160 | 7.28902e+08 | 308162 | 2.57283 | 3(Loss) | true |
| simdjson (reflection) | 1310.78 | 0.0839896 | 5185.87ms | 500299 | 320 | 2.9909e+07 | 363999 | 0.0349573 | 4(Loss) | true |
| simdjson (ondemand) | 1072.74 | 0.899501 | 5826.87ms | 500299 | 80 | 1.28044e+09 | 444768 | 3.38902 | 5(Loss) | true |
