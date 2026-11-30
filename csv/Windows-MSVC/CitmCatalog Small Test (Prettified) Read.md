
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1212.04 | 0.0985977 | 462.805ms | 5839 | 2560 | 52531.4 | 4594.34 | 0.029767 | 2.49485 | 1(Win) | true |
| Jsonifier | 1203.98 | 0.0601795 | 465.508ms | 5839 | 4890 | 37883.2 | 4625.09 | 0.0247994 | 2.51129 | 2(Loss) | true |
| Glaze | 991.989 | 0.0848228 | 565.343ms | 5839 | 2560 | 58040.3 | 5613.48 | 0.158212 | 3.05292 | 3(Loss) | true |
| simdjson (ondemand) | 949.554 | 0.102265 | 591.326ms | 5839 | 2560 | 92072.6 | 5864.34 | 0.0605786 | 3.18839 | 4(Loss) | true |
