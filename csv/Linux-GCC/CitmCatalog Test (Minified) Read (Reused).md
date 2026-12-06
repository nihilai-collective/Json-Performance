
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3252.39 | 0.0537294 | 9175.06ms | 500299 | 2560 | 1.59044e+07 | 146699 | 0.16187 | 0.76106 | 1(Win) | true |
| Jsonifier (two-stage) | 2483.28 | 0.175119 | 5756.97ms | 500299 | 80 | 9.05657e+06 | 192134 | 0.00435225 | 0.996794 | 2(Loss) | true |
| Glaze | 1918.46 | 0.13173 | 7299.16ms | 500299 | 160 | 1.71728e+07 | 248701 | 0.0535141 | 1.29036 | 3(Loss) | true |
| simdjson (reflection) | 1888.96 | 0.114859 | 7314.69ms | 500299 | 320 | 2.69334e+07 | 252584 | 0.00425212 | 1.31051 | 4(Loss) | true |
| simdjson (ondemand) | 1877.52 | 0.135359 | 7300.12ms | 500299 | 320 | 3.78627e+07 | 254123 | 0.437263 | 1.31849 | 5(Loss) | true |
