
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2654.16 | 0.384283 | 6115.18ms | 1151920 | 30 | 7.58952e+07 | 413900 | 1.12594 | 0.932719 | 1(Win) | true |
| Jsonifier (two-stage) | 2559.23 | 0.37137 | 6088.05ms | 1151920 | 40 | 1.01648e+08 | 429252 | 0.938837 | 0.967297 | 2(Loss) | true |
| Glaze | 1452.23 | 0.176971 | 5276.95ms | 1151920 | 80 | 1.43372e+08 | 756460 | 2.17289 | 1.70476 | 3(Loss) | true |
| simdjson (ondemand) | 1203.68 | 0.113795 | 6172.22ms | 1151920 | 160 | 1.7258e+08 | 912664 | 0.113617 | 2.05681 | 4(Loss) | true |
