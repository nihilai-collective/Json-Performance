
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1249.95 | 0.222705 | 7404.21ms | 94653 | 320 | 8.27742e+06 | 72217.5 | 0.0828047 | 1(Win) | true |
| Jsonifier (two-stage) | 1147.16 | 0.138126 | 7777.67ms | 94653 | 640 | 7.56059e+06 | 78688.5 | 0.0792134 | 2(Loss) | true |
| Glaze | 1069.56 | 0.0596409 | 8631.62ms | 94653 | 4890 | 1.23895e+07 | 84397.3 | 0.247317 | 3(Loss) | true |
| simdjson (ondemand) | 873.796 | 0.151133 | 5470.68ms | 94653 | 160 | 3.90018e+06 | 103306 | 0.0126582 | 4(Loss) | true |
