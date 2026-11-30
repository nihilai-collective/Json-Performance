
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2046.68 | 0.118704 | 226.627ms | 4390 | 40 | 235.84 | 2045.58 | 0.00936894 | 1.19439 | 1(Win) | true |
| Jsonifier (two-stage) | 1805.22 | 0.195523 | 251.642ms | 4390 | 4890 | 100549 | 2319.19 | 0.273367 | 1.35507 | 2(Loss) | true |
| Glaze | 1774.72 | 0.253338 | 255.075ms | 4390 | 1280 | 45717.6 | 2359.04 | 0.298651 | 1.37879 | 3(Loss) | true |
| simdjson (reflection) | 1478.62 | 0.0687298 | 297.148ms | 4390 | 40 | 151.485 | 2831.45 | 0.139699 | 1.65683 | 4(Loss) | true |
| simdjson (ondemand) | 1285.27 | 0.114639 | 382.275ms | 4390 | 40 | 557.785 | 3257.4 | 0.299951 | 1.90986 | 5(Loss) | true |
