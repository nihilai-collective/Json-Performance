
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1058.45 | 0.0695537 | 494.967ms | 4630 | 80 | 673.518 | 4171.66 | 0.0230777 | 2.32357 | 1(Win) | true |
| Jsonifier (two-stage) | 968.89 | 0.187366 | 537.052ms | 4630 | 2560 | 186653 | 4557.29 | 0.0616848 | 2.54008 | 2(Loss) | true |
| Glaze | 844.981 | 0.144187 | 611.295ms | 4630 | 40 | 2270.81 | 5225.57 | 0.154768 | 2.91447 | 3(Loss) | true |
| simdjson (ondemand) | 823.788 | 0.0530099 | 636.603ms | 4630 | 160 | 1291.71 | 5360.01 | 0.147636 | 2.9903 | 4(Loss) | true |
