
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25398.3 | 0.240136 | 1745.88ms | 466906 | 640 | 1.13434e+06 | 17531.8 | 0.080521 | 0.0973285 | 1(Win) | true |
| simdjson (ondemand) | 23359.4 | 0.161572 | 1856.18ms | 466906 | 1280 | 1.21417e+06 | 19062 | 0.00460279 | 0.105835 | 2(Loss) | true |
| Glaze | 2702.14 | 0.315673 | 8470.84ms | 466906 | 30 | 8.1178e+06 | 164786 | 0.172317 | 0.916084 | 3(Loss) | true |
