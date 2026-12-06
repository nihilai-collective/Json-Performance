
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3946.35 | 0.115081 | 7357.01ms | 1151920 | 320 | 3.28407e+07 | 278373 | 0.0817456 | 0.627287 | 1(Win) | true |
| Jsonifier | 3491.84 | 0.101347 | 8045.93ms | 1151920 | 1280 | 1.30127e+08 | 314607 | 0.489387 | 0.708934 | 2(Loss) | true |
| simdjson (ondemand) | 2393.56 | 0.103701 | 5892.33ms | 1151920 | 80 | 1.81223e+07 | 458963 | 0.0199622 | 1.03429 | 3(Loss) | true |
| Glaze | 2289.17 | 0.182964 | 6112.14ms | 1151920 | 160 | 1.2335e+08 | 479892 | 0.201917 | 1.08146 | 4(Loss) | true |
