
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2346.38 | 0.0788236 | 868.812ms | 3223 | 640 | 682.364 | 1309.97 | 0.064011 | 2.26141 | 9.15483 | 1.59541 | 0.00123866 | 6.6902e-05 | 2.32702e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1696.82 | 0.0599833 | 924.427ms | 3223 | 320 | 377.795 | 1811.44 | 0.0984303 | 3.10613 | 12.5923 | 2.05306 | 0.00118872 | 3.39358e-05 | 3.87837e-06 | 2(Loss) | true |
| Glaze | 1608.15 | 0.13693 | 931.075ms | 3223 | 80 | 547.969 | 1911.33 | 0.0326891 | 3.27136 | 13.0661 | 2.43376 | 0.00126435 | 3.1027e-05 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1416.49 | 0.0503914 | 959.689ms | 3223 | 4890 | 5846.76 | 2169.94 | 0.178782 | 3.70113 | 14.1095 | 2.34564 | 0.00184493 | 8.40711e-05 | 3.08366e-05 | 4(Loss) | true |
| simdjson (reflection) | 1370.36 | 0.113574 | 969.589ms | 3223 | 640 | 4153.26 | 2242.98 | 0.350859 | 3.82466 | 14.0984 | 2.29227 | 0.00184805 | 0.000100838 | 2.66638e-05 | 5(Loss) | true |
