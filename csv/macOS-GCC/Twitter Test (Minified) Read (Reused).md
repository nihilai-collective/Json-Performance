
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2540.32 | 0.885531 | 5129.74ms | 466906 | 80 | 1.92743e+08 | 175283 | 0.809776 | 1(Win) | true |
| Jsonifier (two-stage) | 2294.27 | 0.28118 | 6130.91ms | 466906 | 30 | 8.93429e+06 | 194082 | 0.201843 | 2(Loss) | true |
| Glaze | 2148.96 | 0.158394 | 6533.62ms | 466906 | 1280 | 1.37876e+08 | 207205 | 0.504093 | 3(Loss) | true |
| simdjson (reflection) | 1511.62 | 0.0874405 | 8819.82ms | 466906 | 320 | 2.12299e+07 | 294569 | 0.424103 | 4(Loss) | true |
| simdjson (ondemand) | 1058.39 | 1.2314 | 5808.44ms | 466906 | 40 | 1.07356e+09 | 420710 | 0.505565 | 5(Loss) | true |
