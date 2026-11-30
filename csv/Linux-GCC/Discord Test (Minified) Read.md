
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2279.02 | 0.40234 | 2318.17ms | 56369 | 160 | 1.44108e+06 | 23588 | 0.0552147 | 1.085 | 1(Win) | true |
| Jsonifier (two-stage) | 1860.79 | 0.412324 | 2830.23ms | 56369 | 80 | 1.13515e+06 | 28889.7 | 0.324707 | 1.32909 | 2(Loss) | true |
| simdjson (reflection) | 1688.23 | 0.386139 | 3212.01ms | 56369 | 160 | 2.41893e+06 | 31842.5 | 0.279463 | 1.46526 | 3(Loss) | true |
| Glaze | 1620.7 | 0.0763318 | 3419.98ms | 56369 | 2560 | 1.64106e+06 | 33169.3 | 0.435622 | 1.52638 | 4(Loss) | true |
| simdjson (ondemand) | 1496.92 | 0.23001 | 3789.31ms | 56369 | 160 | 1.09168e+06 | 35912.1 | 0.167941 | 1.65272 | 5(Loss) | true |
