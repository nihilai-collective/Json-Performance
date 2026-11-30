
----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10819.4 | 0.913983 | 777.757ms | 94653 | 320 | 1.86076e+06 | 8343.2 | 0.221026 | 1(Win) | true |
| simdjson (reflection) | 9735.14 | 0.173355 | 945.285ms | 94653 | 2560 | 661449 | 9272.4 | 0.0668204 | 2(Loss) | true |
| Glaze | 5695.37 | 0.359541 | 1570.96ms | 94653 | 1280 | 4.15654e+06 | 15849.4 | 0.142389 | 3(Loss) | true |
