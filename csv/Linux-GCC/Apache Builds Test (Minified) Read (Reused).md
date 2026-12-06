
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2537.92 | 0.150201 | 4724.71ms | 94653 | 320 | 913283 | 35567.7 | 0.0321585 | 0.97483 | 1(Win) | true |
| Jsonifier (two-stage) | 2357.27 | 0.099651 | 4972.49ms | 94653 | 1280 | 1.8639e+06 | 38293.5 | 0.0255065 | 1.04958 | 2(Loss) | true |
| simdjson (reflection) | 1864.35 | 0.093185 | 5994.78ms | 94653 | 640 | 1.30282e+06 | 48417.9 | 0.327354 | 1.32727 | 3(Loss) | true |
| simdjson (ondemand) | 1788.74 | 0.0479938 | 6242.78ms | 94653 | 4890 | 2.86851e+06 | 50464.7 | 0.252008 | 1.3834 | 4(Loss) | true |
| Glaze | 1683.68 | 0.0443488 | 6500.25ms | 94653 | 4890 | 2.76453e+06 | 53613.6 | 0.165041 | 1.46972 | 5(Loss) | true |
