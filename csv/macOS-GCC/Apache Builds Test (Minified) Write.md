
----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11160.7 | 0.436864 | 794.805ms | 94653 | 2560 | 3.19606e+06 | 8088 | 0.722291 | 1(Win) | true |
| simdjson (reflection) | 9368.58 | 0.532474 | 979.255ms | 94653 | 320 | 842302 | 9635.2 | 0.0497925 | 2(Loss) | true |
| Glaze | 4504.76 | 1.20814 | 2093.65ms | 94653 | 80 | 4.68869e+06 | 20038.4 | 1.4582 | 3(Loss) | true |
