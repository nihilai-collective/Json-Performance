
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1380.82 | 0.202872 | 8261.76ms | 461466 | 80 | 3.34458e+07 | 318716 | 0.0501371 | 1.79274 | 1(Win) | true |
| Jsonifier (two-stage) | 1148.31 | 0.272154 | 9987.58ms | 461466 | 30 | 3.26368e+07 | 383247 | 0.104541 | 2.15571 | 2(Loss) | true |
| Glaze | 1015.01 | 0.395545 | 5672.69ms | 461466 | 30 | 8.82378e+07 | 433582 | 0.0728436 | 2.43896 | 3(Loss) | true |
| simdjson (ondemand) | 741.445 | 0.162318 | 7530.34ms | 461466 | 40 | 3.71294e+07 | 593555 | 0.266522 | 3.33887 | 4(Loss) | true |
