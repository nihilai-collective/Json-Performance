
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3280.68 | 0.283085 | 787.104ms | 25388 | 1280 | 558693 | 7380.15 | 0.237793 | 0.751762 | 1(Win) | true |
| Jsonifier | 3188.77 | 0.0687275 | 816.951ms | 25388 | 30 | 816.947 | 7592.87 | 0.130654 | 0.77357 | 2(Loss) | true |
| simdjson (reflection) | 2924.95 | 0.115865 | 899.002ms | 25388 | 2560 | 235485 | 8277.7 | 0.171468 | 0.843658 | 3(Loss) | true |
| Glaze | 2607.59 | 0.729748 | 1031.63ms | 25388 | 80 | 367296 | 9285.17 | 0.0745257 | 0.946718 | 4(Loss) | true |
| simdjson (ondemand) | 2428.71 | 0.786964 | 1032.9ms | 25388 | 160 | 984775 | 9969.04 | 0.00457688 | 1.01316 | 5(Loss) | true |
