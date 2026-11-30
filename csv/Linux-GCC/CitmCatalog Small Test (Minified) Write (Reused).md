
----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8284.31 | 0.0586077 | 754.346ms | 3223 | 1280 | 60.524 | 371.026 | 0.0225355 | 0.684209 | 2.08439 | 0.269004 | 0.000310512 | 3.12694e-05 | 1.38167e-05 | 1(Win) | true |
| simdjson (reflection) | 7945.09 | 0.228771 | 756.473ms | 3223 | 30 | 23.4989 | 386.867 | 0.13805 | 0.714996 | 2.29693 | 0.27583 | 0.00031027 | 0 | 0 | 2(Loss) | true |
| Glaze | 4068.14 | 0.190415 | 793.922ms | 3223 | 1280 | 2649.38 | 755.553 | 0.258659 | 1.33116 | 4.40243 | 0.633573 | 0.000313179 | 6.30236e-05 | 2.03615e-05 | 3(Loss) | true |
