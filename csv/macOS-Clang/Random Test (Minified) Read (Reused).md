
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1799.56 | 0.0610354 | 8209.42ms | 461466 | 640 | 1.42591e+07 | 244554 | 0.00663561 | 1(Win) | true |
| Jsonifier (two-stage) | 1330.35 | 0.210022 | 5230.3ms | 461466 | 40 | 1.93081e+07 | 330807 | 0.00182889 | 2(Loss) | true |
| Glaze | 1038.41 | 0.12154 | 6387.86ms | 461466 | 160 | 4.24519e+07 | 423809 | 0.00204834 | 3(Loss) | true |
| simdjson (ondemand) | 749.146 | 0.0926956 | 8953.88ms | 461466 | 640 | 1.89778e+08 | 587453 | 0.904809 | 4(Loss) | true |
