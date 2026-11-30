
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3004.98 | 0.0616816 | 924.04ms | 5839 | 2560 | 3344.61 | 1853.09 | 0.267353 | 1.75405 | 7.02329 | 1.2694 | 0.000613266 | 2.16085e-05 | 6.28853e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2747.68 | 0.0586397 | 944.378ms | 5839 | 4890 | 6906.16 | 2026.62 | 0.00378567 | 1.90027 | 7.70235 | 1.19832 | 0.000625019 | 3.32718e-05 | 8.89583e-06 | 2(Loss) | true |
| simdjson (ondemand) | 2432.8 | 0.0507874 | 971.146ms | 5839 | 320 | 432.439 | 2288.93 | 0.00491473 | 2.15535 | 8.38037 | 1.32009 | 0.000886282 | 2.56893e-05 | 5.35194e-07 | 3(Loss) | true |
| simdjson (reflection) | 2369.83 | 0.170815 | 984.056ms | 5839 | 40 | 644.397 | 2349.75 | 0.00070929 | 2.2112 | 8.37369 | 1.29012 | 0.00071502 | 7.7068e-05 | 1.28447e-05 | 4(Loss) | true |
| Glaze | 2003.23 | 0.0884421 | 1019.71ms | 5839 | 2560 | 15473 | 2779.76 | 0.0494121 | 2.60896 | 10.3408 | 1.91985 | 0.00156457 | 6.34874e-05 | 3.92699e-05 | 5(Loss) | true |
