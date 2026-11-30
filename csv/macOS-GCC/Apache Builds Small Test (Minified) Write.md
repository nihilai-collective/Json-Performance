
----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8181.46 | 3.10158 | 33.5281ms | 2632 | 2560 | 231801 | 306.8 | 1.5894 | 1(Win) | true |
| simdjson (reflection) | 6765.38 | 1.93068 | 40.4349ms | 2632 | 4890 | 250910 | 371.017 | 1.31534 | 2(Loss) | true |
| Glaze | 2640.36 | 0.729893 | 103.405ms | 2632 | 4890 | 235436 | 950.655 | 1.37408 | 3(Loss) | true |
