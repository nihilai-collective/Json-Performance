
----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12619.6 | 0.307971 | 766.461ms | 94653 | 1280 | 621163 | 7153 | 1.11424 | 1(Win) | true |
| simdjson (reflection) | 9637.85 | 0.295235 | 991.921ms | 94653 | 1280 | 978713 | 9366 | 0.317039 | 2(Loss) | true |
| Glaze | 6155.09 | 0.586178 | 1502.46ms | 94653 | 160 | 1.18244e+06 | 14665.6 | 0.972342 | 3(Loss) | true |
