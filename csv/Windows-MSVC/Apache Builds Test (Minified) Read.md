
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 867.194 | 0.464823 | 5376.28ms | 94653 | 1280 | 2.99656e+08 | 104092 | 0.617428 | 2.85421 | 1(Win) | true |
| simdjson (ondemand) | 815.382 | 0.205428 | 5685.23ms | 94653 | 2560 | 1.32406e+08 | 110707 | 0.243527 | 3.03557 | 2(Loss) | true |
| Glaze | 803.553 | 0.347696 | 6129.14ms | 94653 | 320 | 4.8819e+07 | 112336 | 0.506059 | 3.08031 | 3(Loss) | true |
| Jsonifier (two-stage) | 743.451 | 0.423057 | 6244.18ms | 94653 | 1280 | 3.37733e+08 | 121418 | 0.344652 | 3.32925 | 4(Loss) | true |
