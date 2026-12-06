
----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11178.4 | 0.759396 | 791.065ms | 94653 | 320 | 1.20335e+06 | 8075.2 | 0.798882 | 1(Win) | true |
| simdjson (reflection) | 10228 | 0.763124 | 965.672ms | 94653 | 40 | 181442 | 8825.6 | 0.0724638 | 2(Loss) | true |
| Glaze | 4811.38 | 0.408436 | 1944.77ms | 94653 | 2560 | 1.50321e+07 | 18761.4 | 2.02106 | 3(Loss) | true |
