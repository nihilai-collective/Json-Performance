
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1016.79 | 0.525636 | 5861.07ms | 461466 | 640 | 3.31256e+09 | 432819 | 0.994223 | 1(Win) | true |
| Jsonifier (two-stage) | 852.722 | 0.456949 | 6640.87ms | 461466 | 640 | 3.55942e+09 | 516098 | 2.27758 | 2(Loss) | true |
| Glaze | 835.878 | 0.175383 | 8001.5ms | 461466 | 30 | 2.55793e+07 | 526498 | 0.340817 | 3(Loss) | true |
| simdjson (ondemand) | 719.879 | 0.181106 | 8867.54ms | 461466 | 30 | 3.67747e+07 | 611337 | 0.121292 | 4(Loss) | true |
| simdjson (reflection) | 665.697 | 1.92394 | 7790ms | 461466 | 30 | 4.85324e+09 | 661094 | 2.50602 | 5(Loss) | true |
