
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 665.481 | 0.126157 | 549.949ms | 3223 | 160 | 5432.39 | 4618.75 | 0.48953 | 3.69212 | 1(Win) | true |
| Jsonifier (two-stage) | 585.187 | 0.162337 | 612.999ms | 3223 | 80 | 5816.46 | 5252.5 | 0.864138 | 4.20846 | 2(Loss) | true |
| Glaze | 523.627 | 0.136878 | 678.304ms | 3223 | 80 | 5164.56 | 5870 | 0.256191 | 4.70045 | 3(Loss) | true |
| simdjson (ondemand) | 469.624 | 0.135627 | 733.346ms | 3223 | 80 | 6303.8 | 6545 | 0.0381825 | 5.24557 | 4(Loss) | true |
