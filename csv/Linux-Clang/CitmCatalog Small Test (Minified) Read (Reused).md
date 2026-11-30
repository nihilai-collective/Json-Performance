
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2263.3 | 0.111107 | 156.037ms | 3223 | 160 | 364.28 | 1358.06 | 0.230038 | 1.07153 | 1(Win) | true |
| Jsonifier (two-stage) | 1792.97 | 0.347194 | 194.487ms | 3223 | 30 | 1062.77 | 1714.3 | 0.0155578 | 1.35768 | 2(Loss) | true |
| Glaze | 1478.14 | 0.14693 | 230.869ms | 3223 | 30 | 280.047 | 2079.43 | 0.0672807 | 1.65238 | 3(Loss) | true |
| simdjson (ondemand) | 1145.66 | 0.0664341 | 292.943ms | 3223 | 160 | 508.294 | 2682.91 | 0.233342 | 2.13734 | 4(Loss) | true |
