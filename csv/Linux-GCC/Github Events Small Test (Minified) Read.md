
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2339.09 | 0.259711 | 71.8614ms | 1691 | 4890 | 15677.8 | 689.441 | 0.193564 | 1.01566 | 1(Win) | true |
| Jsonifier (two-stage) | 1888.3 | 0.136149 | 89.7371ms | 1691 | 160 | 216.32 | 854.031 | 0.266359 | 1.2675 | 2(Loss) | true |
| simdjson (reflection) | 1835.27 | 0.110516 | 90.3865ms | 1691 | 160 | 150.888 | 878.706 | 0.213124 | 1.30688 | 3(Loss) | true |
| Glaze | 1610.07 | 0.0978363 | 102.14ms | 1691 | 80 | 76.8226 | 1001.61 | 0.237799 | 1.49656 | 4(Loss) | true |
| simdjson (ondemand) | 1272.62 | 0.264487 | 132.114ms | 1691 | 30 | 336.993 | 1267.2 | 0.00526067 | 1.90394 | 5(Loss) | true |
