
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1012.46 | 0.215917 | 653.161ms | 5839 | 40 | 5641.03 | 5500 | 0.243013 | 2.43135 | 1(Win) | true |
| Jsonifier | 996.322 | 0.602867 | 652.637ms | 5839 | 640 | 726609 | 5589.06 | 0.601867 | 2.47238 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 829.553 | 0.734609 | 761.513ms | 5839 | 640 | 1.55626e+06 | 6712.66 | 0.0535656 | 2.97086 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 818.096 | 0.210537 | 771.389ms | 5839 | 30 | 6160.92 | 6806.67 | 0.0978474 | 3.011 | 3(Tie) | true |
