
----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 7239.14 | 0.129645 | 45.3414ms | 3223 | 160 | 48.4817 | 424.594 | 0.104621 | 0.320129 | 1(Win) | true |
| Jsonifier | 6584.49 | 0.0743142 | 49.7777ms | 3223 | 640 | 77.0193 | 466.808 | 0.279602 | 0.354199 | 2(Loss) | true |
| Glaze | 2432.54 | 0.123553 | 130.921ms | 3223 | 320 | 779.926 | 1263.57 | 0.315318 | 0.995619 | 3(Loss) | true |
