
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1652.55 | 0.122087 | 5448ms | 94653 | 640 | 2.84627e+06 | 54623.5 | 0.355171 | 1.49737 | 1(Win) | true |
| Jsonifier (two-stage) | 1396.92 | 0.129958 | 6379.07ms | 94653 | 4890 | 3.44863e+07 | 64619.6 | 0.0435114 | 1.7715 | 2(Loss) | true |
| Glaze | 1360.36 | 0.0961769 | 6660.04ms | 94653 | 4890 | 1.99166e+07 | 66356.3 | 0.685062 | 1.81917 | 3(Loss) | true |
| simdjson (ondemand) | 1037.52 | 0.0720481 | 8623.35ms | 94653 | 4890 | 1.92144e+07 | 87003.4 | 0.0776172 | 2.38545 | 4(Loss) | true |
