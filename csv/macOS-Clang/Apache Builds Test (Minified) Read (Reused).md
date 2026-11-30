
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1717.27 | 0.116934 | 6918.28ms | 94653 | 2560 | 9.67189e+06 | 52564.8 | 0.347922 | 1(Win) | true |
| Jsonifier (two-stage) | 1501.48 | 0.338973 | 7867.64ms | 94653 | 320 | 1.32896e+07 | 60119.4 | 0.375514 | 2(Loss) | true |
| Glaze | 1346.43 | 0.110954 | 8256.18ms | 94653 | 4890 | 2.70583e+07 | 67042.7 | 0.199972 | 3(Loss) | true |
| simdjson (ondemand) | 981.568 | 0.251962 | 5628.61ms | 94653 | 640 | 3.4362e+07 | 91963.2 | 0.0108676 | 4(Loss) | true |
