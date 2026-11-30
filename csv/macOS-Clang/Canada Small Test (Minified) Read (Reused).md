
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 852.369 | 0.116299 | 653.969ms | 4630 | 1280 | 46459.1 | 5180.28 | 0.00880666 | 1(Win) | true |
| Jsonifier (two-stage) | 745.045 | 0.0928879 | 736.156ms | 4630 | 2560 | 77580.8 | 5926.5 | 0.0680935 | 2(Loss) | true |
| Glaze | 560.756 | 0.0333465 | 904.177ms | 4630 | 160 | 1103.15 | 7874.21 | 0.0431182 | 3(Loss) | true |
| simdjson (ondemand) | 510.507 | 0.107065 | 1016.61ms | 4630 | 2560 | 219528 | 8649.27 | 0.403534 | 4(Loss) | true |
