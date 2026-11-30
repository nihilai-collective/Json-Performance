
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4455.44 | 0.171103 | 7334.47ms | 1151920 | 160 | 2.84772e+07 | 246565 | 0.0680619 | 1.12428 | 5.71786 | 1.19382 | 0.00310973 | 0.0116445 | 2.51428e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 4001.67 | 0.128194 | 8101.36ms | 1151920 | 640 | 7.92638e+07 | 274525 | 0.0458554 | 1.24272 | 5.97349 | 0.937617 | 0.0047546 | 0.0484071 | 5.54902e-05 | 2(Loss) | true |
| Glaze | 2839.29 | 0.0883656 | 5490.5ms | 1151920 | 320 | 3.74061e+07 | 386913 | 0.0650683 | 1.76408 | 8.12234 | 1.55692 | 0.00550397 | 0.00903361 | 4.86823e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2624.18 | 0.0827687 | 5835.62ms | 1151920 | 640 | 7.68371e+07 | 418629 | 0.102419 | 1.89421 | 8.5162 | 1.1487 | 0.00450704 | 0.0350159 | 2.9029e-05 | 4(Loss) | true |
