
----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9306.09 | 0.260169 | 809.026ms | 6938 | 4890 | 16732.3 | 710.996 | 0.692608 | 0.575032 | 1.88383 | 0.280196 | 0.000146197 | 3.37491e-05 | 1.22027e-05 | 1(Win) | true |
| Glaze | 3366.91 | 0.177413 | 941.53ms | 6960 | 4890 | 59818.5 | 1971.41 | 0.0754347 | 1.52342 | 4.22989 | 0.721983 | 0.000314094 | 4.47782e-05 | 1.13121e-05 | 2(Loss) | true |
