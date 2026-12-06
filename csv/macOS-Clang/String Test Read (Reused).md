
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1640.05 | 0.100056 | 305.401ms | 4215 | 80 | 481.126 | 2450.99 | 0.0392853 | 1(Win) | true |
| Glaze | 1078.18 | 0.0747518 | 429.594ms | 4215 | 4890 | 37980.9 | 3728.26 | 0.251464 | 2(Loss) | true |
| simdjson (ondemand) | 862.492 | 0.0749549 | 525.927ms | 4215 | 4890 | 59675.3 | 4660.61 | 0.386566 | 3(Loss) | true |
