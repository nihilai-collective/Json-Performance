
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 846.277 | 0.0325298 | 677.433ms | 4630 | 320 | 921.831 | 5217.57 | 0.051775 | 1(Win) | true |
| Jsonifier (two-stage) | 752.844 | 0.0396133 | 733.396ms | 4630 | 160 | 863.68 | 5865.11 | 0.0182189 | 2(Loss) | true |
| Glaze | 559.028 | 0.0504555 | 902.046ms | 4630 | 80 | 1270.58 | 7898.55 | 0.0186708 | 3(Loss) | true |
| simdjson (ondemand) | 511.035 | 0.0543088 | 1044.32ms | 4630 | 30 | 660.575 | 8640.33 | 0.0973131 | 4(Loss) | true |
