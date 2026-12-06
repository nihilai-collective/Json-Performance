
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1264 | 0.0426021 | 9875.32ms | 500299 | 640 | 1.65504e+07 | 377471 | 0.199198 | 4.00346 | 17.7279 | 3.19774 | 0.0166114 | 0.0078484 | 2.64498e-05 | 1(Win) | true |
| simdjson (ondemand) | 1146.07 | 0.12904 | 5381.51ms | 500299 | 80 | 2.30875e+07 | 416312 | 0.119173 | 4.42796 | 18.6191 | 2.98657 | 0.0184825 | 0.0137148 | 4.11504e-05 | 2(Loss) | true |
