
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 701.914 | 0.0808379 | 657.297ms | 4630 | 80 | 2068.78 | 6290.68 | 0.0839247 | 1(Win) | true |
| Jsonifier (two-stage) | 627.466 | 0.134549 | 718.484ms | 4630 | 1280 | 114750 | 7037.05 | 1.16478 | 2(Loss) | true |
| Glaze | 494.658 | 0.0697578 | 906.754ms | 4630 | 30 | 1163.21 | 8926.4 | 0.015308 | 3(Loss) | true |
| simdjson (ondemand) | 454.474 | 0.0481193 | 998.827ms | 4630 | 80 | 1748.53 | 9715.66 | 0.0525935 | 4(Loss) | true |
