
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2250.35 | 0.103943 | 158.346ms | 3223 | 40 | 80.625 | 1365.88 | 0.0616591 | 1.07692 | 1(Win) | true |
| Jsonifier (two-stage) | 1810.9 | 0.10889 | 190.75ms | 3223 | 40 | 136.635 | 1697.33 | 0.0623919 | 1.34515 | 2(Loss) | true |
| Glaze | 1535.29 | 0.118213 | 223.12ms | 3223 | 30 | 168.033 | 2002.03 | 0.0648918 | 1.59051 | 3(Loss) | true |
| simdjson (ondemand) | 1489.31 | 0.0669718 | 229.505ms | 3223 | 160 | 305.672 | 2063.84 | 0.418443 | 1.64014 | 4(Loss) | true |
| simdjson (reflection) | 1372.1 | 0.20567 | 269.359ms | 3223 | 30 | 636.809 | 2240.13 | 0.138576 | 1.78092 | 5(Loss) | true |
