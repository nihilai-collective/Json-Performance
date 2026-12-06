
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2073.68 | 0.0888454 | 7136.3ms | 461466 | 640 | 2.27534e+07 | 212226 | 0.00237444 | 1.19376 | 1(Win) | true |
| Jsonifier (two-stage) | 1910.64 | 0.154606 | 7651.98ms | 461466 | 80 | 1.01453e+07 | 230336 | 0.0243563 | 1.29563 | 2(Loss) | true |
| simdjson (reflection) | 1526.39 | 0.0999308 | 8861.92ms | 461466 | 160 | 1.32822e+07 | 288320 | 0.0766728 | 1.62183 | 3(Loss) | true |
| simdjson (ondemand) | 1462.53 | 0.0585028 | 9093.15ms | 461466 | 1280 | 3.96673e+07 | 300908 | 0.0522286 | 1.69266 | 4(Loss) | true |
| Glaze | 1295.66 | 0.0794001 | 5140.1ms | 461466 | 640 | 4.655e+07 | 339664 | 0.100905 | 1.91066 | 5(Loss) | true |
