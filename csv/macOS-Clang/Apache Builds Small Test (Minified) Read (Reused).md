
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2211.48 | 0.0646342 | 141.166ms | 2632 | 640 | 344.436 | 1135.02 | 0.0229845 | 1(Win) | true |
| Jsonifier (two-stage) | 1824.78 | 0.0890601 | 183.89ms | 2632 | 160 | 240.124 | 1375.54 | 0.152445 | 2(Loss) | true |
| Glaze | 1622.26 | 0.496897 | 196.744ms | 2632 | 30 | 1773.31 | 1547.27 | 1.00091 | 3(Loss) | true |
| simdjson (ondemand) | 1265.3 | 0.121549 | 224.136ms | 2632 | 4890 | 28431.3 | 1983.78 | 0.0522556 | 4(Loss) | true |
