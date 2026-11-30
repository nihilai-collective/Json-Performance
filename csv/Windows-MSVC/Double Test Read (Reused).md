
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1100.07 | 0.467388 | 163.3ms | 1811 | 40 | 2153.85 | 1570 | 0 | 2.21052 | 1(Win) | true |
| Glaze | 385.299 | 0.103298 | 360.528ms | 1811 | 80 | 1715.19 | 4482.5 | 0.111421 | 6.36663 | 2(Loss) | true |
| simdjson (ondemand) | 336.231 | 0.174209 | 527.793ms | 1811 | 30 | 2402.3 | 5136.67 | 0.0649351 | 7.32049 | 3(Loss) | true |
