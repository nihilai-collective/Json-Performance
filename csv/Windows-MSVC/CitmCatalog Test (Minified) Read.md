
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1346.58 | 0.233001 | 9339.62ms | 500299 | 80 | 5.45255e+07 | 354321 | 0.342313 | 1.83834 | 1(Win) | true |
| Jsonifier (two-stage) | 1092.12 | 0.485628 | 5794.43ms | 500299 | 30 | 1.35035e+08 | 436877 | 1.74377 | 2.2667 | 2(Loss) | true |
| Glaze | 621.275 | 0.284506 | 9587.52ms | 500299 | 30 | 1.43217e+08 | 767973 | 0.015628 | 3.98489 | 3(Loss) | true |
| simdjson (ondemand) | 560.681 | 0.34819 | 5652.69ms | 500299 | 40 | 3.51173e+08 | 850970 | 0.0704581 | 4.41558 | 4(Loss) | true |
