
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3075.62 | 0.0678013 | 5024.69ms | 1151920 | 640 | 3.75349e+07 | 357182 | 0.0829595 | 0.988064 | 1(Win) | true |
| Jsonifier | 3018.82 | 0.108369 | 5075.85ms | 1151920 | 640 | 9.95319e+07 | 363903 | 0.0308814 | 1.00672 | 2(Loss) | true |
| Glaze | 1796.22 | 0.0522907 | 8248.31ms | 1151920 | 640 | 6.5457e+07 | 611594 | 0.00909591 | 1.69202 | 3(Loss) | true |
| simdjson (ondemand) | 1579.04 | 0.107003 | 9250.87ms | 1151920 | 320 | 1.77336e+08 | 695712 | 0.0044916 | 1.92468 | 4(Loss) | true |
