
----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1172.71 | 2.53536 | 159.448ms | 1997 | 160 | 271251 | 1624 | 0.0984252 | 1(Win) | true |
| simdjson (reflection) | 924.598 | 0.619157 | 216.513ms | 1997 | 2560 | 416382 | 2059.8 | 0.980488 | 2(Loss) | true |
| Glaze | 567.558 | 0.743638 | 287.874ms | 1798 | 640 | 323044 | 3021.2 | 0.905274 | 3(Loss) | true |
