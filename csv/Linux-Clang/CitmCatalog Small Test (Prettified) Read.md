
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2547.08 | 0.339249 | 223.745ms | 5839 | 1280 | 70410.9 | 2186.23 | 0.000536022 | 0.959422 | 1(Win) | true |
| Jsonifier | 2467.5 | 0.0522627 | 231.04ms | 5839 | 80 | 111.285 | 2256.74 | 0.0171679 | 0.990912 | 2(Loss) | true |
| simdjson (ondemand) | 1887.23 | 0.104316 | 299.547ms | 5839 | 40 | 378.958 | 2950.62 | 0.260225 | 1.29998 | 3(Loss) | true |
| Glaze | 1753.6 | 0.0802161 | 320.57ms | 5839 | 40 | 259.538 | 3175.47 | 0.0920274 | 1.40006 | 4(Loss) | true |
