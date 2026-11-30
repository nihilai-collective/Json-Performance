
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1243.98 | 0.104274 | 7295.16ms | 94653 | 2560 | 1.46566e+07 | 72563.9 | 0.681757 | 1(Win) | true |
| Jsonifier (two-stage) | 1176.22 | 0.243696 | 8033.29ms | 94653 | 160 | 5.59644e+06 | 76744.5 | 0.363399 | 2(Loss) | true |
| Glaze | 1025.89 | 0.513797 | 8858.89ms | 94653 | 320 | 6.5403e+07 | 87989.7 | 0.218406 | 3(Loss) | true |
| simdjson (ondemand) | 773.776 | 0.965406 | 5827.68ms | 94653 | 40 | 5.07364e+07 | 116659 | 0.438506 | 4(Loss) | true |
