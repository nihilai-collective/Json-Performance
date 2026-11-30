
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2802.61 | 1.07666 | 4108.92ms | 108313 | 80 | 1.25975e+07 | 36856.8 | 0.0948721 | 1(Win) | true |
| Jsonifier (two-stage) | 1683.14 | 0.472423 | 6220.79ms | 108313 | 640 | 5.37973e+07 | 61370.5 | 0.746474 | 2(Loss) | true |
| Glaze | 1530.39 | 0.42281 | 7547.62ms | 108313 | 160 | 1.30307e+07 | 67496.1 | 0.545273 | 3(Loss) | true |
| simdjson (ondemand) | 638.904 | 0.266137 | 8379.11ms | 108313 | 640 | 1.1849e+08 | 161676 | 1.0203 | 4(Loss) | true |
