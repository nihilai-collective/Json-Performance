
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7852.64 | 0.0887963 | 5794.74ms | 466906 | 1280 | 3.2451e+06 | 56704 | 0.385817 | 1(Win) | true |
| simdjson (ondemand) | 7546.51 | 0.0930434 | 6078.91ms | 466906 | 2560 | 7.71575e+06 | 59004.3 | 0.101459 | 2(Loss) | true |
| Glaze | 1759.53 | 0.200237 | 6543.54ms | 466906 | 30 | 7.70329e+06 | 253065 | 0.0114713 | 3(Loss) | true |
