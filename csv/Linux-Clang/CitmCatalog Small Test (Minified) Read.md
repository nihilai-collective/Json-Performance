
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1673.62 | 0.173331 | 920.371ms | 3223 | 4890 | 49553.1 | 1836.56 | 0.711133 | 3.07925 | 11.5991 | 2.24853 | 0.00110536 | 6.56072e-05 | 1.86543e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1358.77 | 0.264463 | 964.861ms | 3223 | 1280 | 45810.6 | 2262.11 | 0.0949615 | 3.78765 | 15.0292 | 2.61713 | 0.00104789 | 0.000115382 | 4.53285e-05 | 2(Loss) | true |
| Glaze | 1276.37 | 0.410922 | 978.229ms | 3223 | 640 | 62670.4 | 2408.14 | 0.25738 | 4.02116 | 15.3968 | 2.92864 | 0.00147718 | 3.5875e-05 | 2.90878e-06 | 3(Loss) | true |
| simdjson (ondemand) | 968.383 | 0.231778 | 1056.96ms | 3223 | 1280 | 69275.8 | 3174.05 | 0.0184637 | 5.28191 | 19.5389 | 3.12566 | 0.00221189 | 0.00022737 | 0.000127502 | 4(Loss) | true |
