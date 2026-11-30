
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2574.99 | 0.0483956 | 5517.6ms | 1151920 | 640 | 2.72826e+07 | 426626 | 0.22231 | 1.95504 | 8.49087 | 1.42797 | 0.00841856 | 0.0354551 | 3.25123e-05 | 1(Win) | true |
| simdjson (ondemand) | 2383.52 | 0.0506526 | 5959.47ms | 1151920 | 640 | 3.48811e+07 | 460897 | 0.007835 | 2.11558 | 8.78373 | 1.33741 | 0.00915028 | 0.0383751 | 1.8655e-05 | 2(Loss) | true |
