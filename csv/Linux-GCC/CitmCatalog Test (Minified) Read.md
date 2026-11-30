
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2576.87 | 0.0331551 | 9878.96ms | 500299 | 2560 | 9.64756e+06 | 185156 | 0.0438098 | 1.94817 | 8.83333 | 1.66416 | 0.00945875 | 0.00594624 | 8.47142e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1902.25 | 0.140068 | 6654.4ms | 500299 | 40 | 4.93702e+06 | 250821 | 0.242555 | 2.6549 | 12.0393 | 2.14582 | 0.0136615 | 0.0364877 | 9.42436e-05 | 2(Loss) | true |
| Glaze | 1822.98 | 0.0537547 | 6878.9ms | 500299 | 640 | 1.2668e+07 | 261726 | 0.000379689 | 2.75283 | 11.6158 | 2.25981 | 0.0137778 | 0.00397955 | 0.000116443 | 3(Loss) | true |
| simdjson (reflection) | 1479.8 | 0.119503 | 8482.59ms | 500299 | 40 | 5.93836e+06 | 322423 | 0.0670821 | 3.40838 | 13.7605 | 2.38943 | 0.0171766 | 0.0334756 | 0.000210474 | 4(Loss) | true |
| simdjson (ondemand) | 1445.1 | 0.22608 | 8681.13ms | 500299 | 40 | 2.22867e+07 | 330165 | 0.042512 | 3.47 | 14.156 | 2.44051 | 0.016462 | 0.036731 | 0.000145613 | 5(Loss) | true |
