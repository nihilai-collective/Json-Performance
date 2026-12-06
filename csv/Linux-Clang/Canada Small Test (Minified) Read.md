
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 881.657 | 0.138932 | 551.704ms | 4630 | 4890 | 236743 | 5008.2 | 0.166694 | 2.79292 | 1(Win) | true |
| Jsonifier (two-stage) | 835.512 | 0.0790679 | 554.093ms | 4630 | 40 | 698.421 | 5284.8 | 0.284911 | 2.948 | 2(Loss) | true |
| Glaze | 744.254 | 0.0767453 | 606.768ms | 4630 | 80 | 1658.49 | 5932.8 | 0.0341439 | 3.3116 | 3(Loss) | true |
| simdjson (ondemand) | 733.084 | 0.0846108 | 627.979ms | 4630 | 40 | 1038.88 | 6023.2 | 0.149751 | 3.36298 | 4(Loss) | true |
