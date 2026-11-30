
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2109.78 | 0.212412 | 6828.74ms | 500299 | 1280 | 2.95361e+08 | 226148 | 0.187841 | 1(Win) | true |
| Jsonifier (two-stage) | 1298.33 | 0.75873 | 9832.46ms | 500299 | 30 | 2.3323e+08 | 367489 | 0.333741 | 2(Loss) | true |
| Glaze | 1196.05 | 0.913144 | 6058.79ms | 500299 | 80 | 1.06152e+09 | 398915 | 2.87463 | 3(Loss) | true |
| simdjson (ondemand) | 770.412 | 0.738503 | 8400.29ms | 500299 | 320 | 6.69371e+09 | 619308 | 1.58784 | 4(Loss) | true |
