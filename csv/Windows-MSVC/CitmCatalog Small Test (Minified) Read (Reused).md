
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1155.52 | 0.42139 | 339.732ms | 3223 | 40 | 5025.64 | 2660 | 0 | 2.61253 | 1(Win) | true |
| Jsonifier (two-stage) | 893.637 | 0.0809658 | 417.473ms | 3223 | 4890 | 37923.7 | 3439.53 | 0.0135837 | 3.37809 | 2(Loss) | true |
| Glaze | 838.35 | 0.0681912 | 427.157ms | 3223 | 4890 | 30565.8 | 3666.36 | 0.0278917 | 3.60562 | 3(Loss) | true |
| simdjson (ondemand) | 714.455 | 0.0982395 | 486.356ms | 3223 | 2560 | 45728.1 | 4302.15 | 0.129672 | 4.23486 | 4(Loss) | true |
