
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1988.07 | 0.278124 | 2527.46ms | 53331 | 320 | 1.62003e+06 | 25582.8 | 0.0932892 | 1.24403 | 1(Win) | true |
| Jsonifier (two-stage) | 1607.83 | 0.0723151 | 3248.01ms | 53331 | 4890 | 2.55885e+06 | 31632.9 | 0.401144 | 1.53794 | 2(Loss) | true |
| Glaze | 1421.1 | 0.0984973 | 3585.02ms | 53331 | 2560 | 3.18126e+06 | 35789.5 | 0.269166 | 1.7409 | 3(Loss) | true |
| simdjson (ondemand) | 962.905 | 0.0965226 | 5159.11ms | 53331 | 1280 | 3.32706e+06 | 52819.8 | 0.138002 | 2.56977 | 4(Loss) | true |
