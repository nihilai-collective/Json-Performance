
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1958.48 | 0.340038 | 5834.32ms | 466906 | 640 | 3.82523e+08 | 227358 | 5.36818 | -(Win) | false |
| Jsonifier (two-stage) | 1757.94 | 0.264793 | 6868.48ms | 466906 | 640 | 2.87903e+08 | 253295 | 0.44334 | 2(Loss) | true |
| Glaze | 1707.85 | 0.219752 | 7128.5ms | 466906 | 40 | 1.31306e+07 | 260723 | 0.0736956 | 3(Loss) | true |
| simdjson (reflection) | 1362.59 | 0.138021 | 9018.43ms | 466906 | 80 | 1.62745e+07 | 326787 | 0.40409 | 4(Loss) | true |
| simdjson (ondemand) | 1052.72 | 0.180997 | 5887.36ms | 466906 | 40 | 2.34442e+07 | 422976 | 0.136364 | 5(Loss) | true |
