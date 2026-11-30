
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1281.82 | 0.0568257 | 1099.77ms | 5092 | 320 | 1483.06 | 3788.44 | 0.0191335 | 4.06236 | 16.446 | 3.1198 | 0.0014416 | 2.88443e-05 | 4.29595e-06 | 1(Win) | true |
| simdjson (ondemand) | 1136.67 | 0.0236622 | 1150.07ms | 5092 | 4890 | 4997.2 | 4272.21 | 0.0931658 | 4.54741 | 17.8934 | 3.16064 | 0.00267427 | 4.97191e-05 | 1.1727e-05 | 2(Loss) | true |
