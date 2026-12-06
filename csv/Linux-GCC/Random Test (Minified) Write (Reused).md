
----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17749.1 | 0.120874 | 2576.5ms | 461466 | 2560 | 2.29949e+06 | 24795 | 0.257763 | 0.139252 | 1(Win) | true |
| simdjson (reflection) | 10427.8 | 0.426875 | 4286.52ms | 461466 | 80 | 2.59651e+06 | 42203.5 | 0.270158 | 0.237216 | 2(Loss) | true |
| Glaze | 3894.79 | 0.233698 | 5824.77ms | 461466 | 80 | 5.57843e+06 | 112994 | 1.08114 | 0.635516 | 3(Loss) | true |
