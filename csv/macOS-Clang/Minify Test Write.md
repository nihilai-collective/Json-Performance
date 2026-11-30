
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (ondemand) | 7565.75 | 0.0330003 | 6032.45ms | 466906 | 30 | 11316.5 | 58854.2 | 0.656392 | 1(Win) | true |
| Jsonifier | 6981.17 | 0.279252 | 6057.03ms | 466906 | 1280 | 4.06073e+07 | 63782.4 | 0.292932 | 2(Loss) | true |
| Glaze | 1733.66 | 0.0861066 | 6713.09ms | 466906 | 1280 | 6.26058e+07 | 256842 | 0.286421 | 3(Loss) | true |
