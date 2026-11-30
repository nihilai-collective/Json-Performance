
----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11926.1 | 0.0333416 | 4768.7ms | 500299 | 2560 | 455487 | 40006.6 | 0.0648301 | 0.41797 | 1.86392 | 0.223093 | 0.00119009 | 0.00378236 | 4.26386e-06 | 1(Win) | true |
| simdjson (reflection) | 11761.4 | 0.0587387 | 4803.68ms | 500299 | 1280 | 726772 | 40566.7 | 0.222942 | 0.424407 | 1.90819 | 0.192705 | 0.000981493 | 0.002701 | 9.35066e-06 | 2(Loss) | true |
| Glaze | 5881.23 | 0.103723 | 8901.66ms | 500299 | 1280 | 9.06322e+06 | 81126.3 | 0.222868 | 0.844173 | 3.76492 | 0.550525 | 0.00134294 | 0.0284084 | 9.85973e-06 | 3(Loss) | true |
