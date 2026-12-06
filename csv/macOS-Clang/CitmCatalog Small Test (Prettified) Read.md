
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1794.37 | 0.106395 | 316.386ms | 5839 | 40 | 436.071 | 3103.32 | 0.0147713 | 1(Win) | true |
| Jsonifier (two-stage) | 1666.27 | 0.061632 | 340.522ms | 5839 | 160 | 678.762 | 3341.89 | 0.0244936 | 2(Loss) | true |
| Glaze | 1276.21 | 0.197496 | 447.741ms | 5839 | 1280 | 95052 | 4363.32 | 0.0458514 | 3(Loss) | true |
| simdjson (ondemand) | 1202.79 | 0.140612 | 469.399ms | 5839 | 80 | 3390.27 | 4629.68 | 0.37399 | 4(Loss) | true |
