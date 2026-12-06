
----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17795.1 | 0.0941169 | 2486.89ms | 461466 | 2560 | 1.38692e+06 | 24730.8 | 0.0650754 | 0.138953 | 1(Win) | true |
| simdjson (reflection) | 10728 | 0.293511 | 4277.58ms | 461466 | 320 | 4.63916e+06 | 41022.3 | 0.203749 | 0.230621 | 2(Loss) | true |
| Glaze | 3787.94 | 0.0519133 | 5981.06ms | 461466 | 2560 | 9.31259e+06 | 116182 | 0.260916 | 0.653396 | 3(Loss) | true |
