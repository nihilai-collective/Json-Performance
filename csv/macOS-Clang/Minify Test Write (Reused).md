
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7865.33 | 0.0354334 | 5764.92ms | 466906 | 30 | 12071.8 | 56612.5 | 0.0783126 | 1(Win) | true |
| simdjson (ondemand) | 7616.64 | 0.0917436 | 5997.16ms | 466906 | 1280 | 3.68208e+06 | 58461 | 0.00839573 | 2(Loss) | true |
| Glaze | 1740.25 | 0.204617 | 6827.53ms | 466906 | 160 | 4.38572e+07 | 255870 | 0.188269 | 3(Loss) | true |
