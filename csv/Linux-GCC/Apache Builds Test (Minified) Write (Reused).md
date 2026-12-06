
----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26609.1 | 0.0439602 | 345.388ms | 94653 | 40 | 88.9583 | 3392.38 | 0.00712433 | 0.092294 | 1(Win) | true |
| simdjson (reflection) | 15769.1 | 0.0280407 | 584.065ms | 94653 | 40 | 103.061 | 5724.38 | 0.16521 | 0.156289 | 2(Loss) | true |
| Glaze | 7137.88 | 0.13233 | 1269.81ms | 94653 | 1280 | 358476 | 12646.4 | 0.16534 | 0.346135 | 3(Loss) | true |
