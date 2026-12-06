
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3054.58 | 0.299746 | 206.529ms | 5839 | 2560 | 76439.9 | 1823 | 0.0394969 | 0.796493 | 1(Win) | true |
| Jsonifier | 2924 | 0.407642 | 211.173ms | 5839 | 1280 | 77142 | 1904.41 | 0.326747 | 0.834888 | 2(Loss) | true |
| simdjson (ondemand) | 2008.33 | 0.234127 | 295.992ms | 5839 | 40 | 1685.65 | 2772.7 | 0.119159 | 1.21952 | 3(Loss) | true |
| Glaze | 1992.24 | 0.139604 | 303.326ms | 5839 | 30 | 456.783 | 2795.1 | 0.321832 | 1.2306 | 4(Loss) | true |
