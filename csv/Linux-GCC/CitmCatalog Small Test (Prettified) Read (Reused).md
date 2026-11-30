
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2891.28 | 0.140792 | 214.382ms | 5839 | 30 | 220.585 | 1925.97 | 0.0554141 | 0.8441 | 1(Win) | true |
| simdjson (ondemand) | 2526.04 | 0.0580064 | 241.75ms | 5839 | 160 | 261.619 | 2204.44 | 0.17632 | 0.96794 | 2(Loss) | true |
| simdjson (reflection) | 2338.31 | 0.360631 | 268.37ms | 5839 | 640 | 47204.2 | 2381.43 | 0.355399 | 1.04656 | 3(Loss) | true |
| Jsonifier | 2320.56 | 0.0633098 | 258.506ms | 5839 | 80 | 184.639 | 2399.64 | 0.0964617 | 1.0548 | 4(Loss) | true |
| Glaze | 2065.95 | 0.0868265 | 298.666ms | 5839 | 30 | 164.309 | 2695.37 | 0.0593964 | 1.18562 | 5(Loss) | true |
