
----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20256.1 | 0.208699 | 446.958ms | 94653 | 4890 | 422971 | 4456.35 | 0.0809253 | 0.121445 | 1(Win) | true |
| simdjson (reflection) | 13812.5 | 0.118285 | 687.574ms | 94653 | 4890 | 292212 | 6535.27 | 0.234606 | 0.178478 | 2(Loss) | true |
| Glaze | 6425.94 | 0.218911 | 1412.66ms | 94653 | 1280 | 1.21044e+06 | 14047.5 | 0.370288 | 0.384484 | 3(Loss) | true |
