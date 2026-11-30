
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5811.31 | 0.24699 | 5507.35ms | 631514 | 160 | 1.04833e+07 | 103636 | 0.144252 | 1(Win) | true |
| Jsonifier | 5772.04 | 0.0724389 | 5687.42ms | 631514 | 2560 | 1.46249e+07 | 104341 | 0.642509 | 2(Loss) | true |
| simdjson (ondemand) | 4925.82 | 0.110492 | 6485.05ms | 631514 | 640 | 1.16801e+07 | 122266 | 0.223559 | 3(Loss) | true |
| Glaze | 2797.32 | 0.0677575 | 5746.21ms | 631514 | 640 | 1.362e+07 | 215299 | 0.037563 | 4(Loss) | true |
