
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4367.58 | 0.357707 | 7316.45ms | 1151920 | 160 | 1.29521e+08 | 251525 | 0.0609781 | 0.566778 | 1(Win) | true |
| Jsonifier | 3991.56 | 0.0650013 | 7948.6ms | 1151920 | 1280 | 4.0965e+07 | 275220 | 0.200551 | 0.620186 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2451.12 | 0.258005 | 6117.3ms | 1151920 | 40 | 5.34851e+07 | 448186 | 0.287932 | 1.00998 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2445.06 | 0.0895752 | 6133.9ms | 1151920 | 640 | 1.03663e+08 | 449297 | 0.461525 | 1.01249 | 3(Tie) | true |
