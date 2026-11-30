
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1459.25 | 0.317901 | 7796.96ms | 466906 | 1280 | 1.20447e+09 | 305141 | 0.14169 | 2.0824 | 1(Win) | true |
| Glaze | 1248.32 | 0.171348 | 9329.06ms | 466906 | 30 | 1.12069e+07 | 356700 | 0.216333 | 2.43445 | 2(Loss) | true |
| Jsonifier (two-stage) | 1130.36 | 0.365187 | 5010.7ms | 466906 | 640 | 1.32445e+09 | 393925 | 0.178135 | 2.68841 | 3(Loss) | true |
| simdjson (ondemand) | 960.787 | 0.267927 | 5902ms | 466906 | 640 | 9.86773e+08 | 463450 | 0.0349068 | 3.16305 | 4(Loss) | true |
