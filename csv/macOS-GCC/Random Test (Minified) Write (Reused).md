
----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11632 | 0.306813 | 3856.55ms | 461466 | 640 | 8.62388e+06 | 37834.4 | 0.244679 | 1(Win) | true |
| simdjson (reflection) | 7054.37 | 0.499126 | 6096.43ms | 461466 | 640 | 6.20531e+07 | 62385.2 | 0.987189 | 2(Loss) | true |
| Glaze | 2375.58 | 0.181606 | 9499.88ms | 461466 | 2560 | 2.89762e+08 | 185255 | 2.31408 | 3(Loss) | true |
