
----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19595.1 | 0.0986655 | 7817.96ms | 1439562 | 2560 | 1.22331e+07 | 70062 | 0.326635 | 0.256623 | 0.696963 | 0.0780071 | 0.000491513 | 0.0185453 | 5.30869e-06 | 1(Win) | true |
| Glaze | 5695.9 | 0.211309 | 6393.19ms | 1439584 | 320 | 8.30113e+07 | 241032 | 0.211023 | 0.87662 | 3.12255 | 0.499206 | 0.000882599 | 0.0618319 | 7.54124e-06 | 2(Loss) | true |
| simdjson (reflection) | 563.132 | 0.885357 | 7671.12ms | 1439562 | 40 | 1.86354e+10 | 2.43793e+06 | 0.133754 | 8.93353 | 35.565 | 6.42592 | 0.0160157 | 0.311129 | 0.0145127 | 3(Loss) | true |
