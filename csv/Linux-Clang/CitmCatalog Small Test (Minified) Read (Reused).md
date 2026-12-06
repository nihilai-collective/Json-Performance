
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2307.64 | 0.0802611 | 149.591ms | 3223 | 80 | 91.429 | 1331.96 | 0.376776 | 1.05091 | 1(Win) | true |
| Jsonifier (two-stage) | 1785.89 | 0.211065 | 193.121ms | 3223 | 4890 | 64528.5 | 1721.1 | 0.550314 | 1.36422 | 2(Loss) | true |
| Glaze | 1529.77 | 0.117787 | 219.414ms | 3223 | 40 | 224.038 | 2009.25 | 0.101924 | 1.59645 | 3(Loss) | true |
| simdjson (ondemand) | 1173.32 | 0.0808265 | 283.572ms | 3223 | 80 | 358.661 | 2619.65 | 0.0582478 | 2.08773 | 4(Loss) | true |
