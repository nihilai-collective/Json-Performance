
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1481.64 | 0.0418791 | 942.473ms | 3223 | 4890 | 3690.94 | 2074.52 | 0.0594193 | 3.54305 | 14.3999 | 2.6314 | 0.00145123 | 4.92371e-05 | 9.32713e-06 | 1(Win) | true |
| simdjson (ondemand) | 1225.36 | 0.0372872 | 990.621ms | 3223 | 4890 | 4277.8 | 2508.4 | 0.0112496 | 4.25994 | 16.2699 | 2.78498 | 0.00249751 | 7.84241e-05 | 2.39841e-05 | 2(Loss) | true |
