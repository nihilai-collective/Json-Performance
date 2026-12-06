
----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1630.79 | 0.0957456 | 9075.06ms | 1151920 | 80 | 3.32793e+07 | 673633 | 0.0289318 | 3.1089 | 15.4526 | 3.0825 | 0.00699152 | 0.0341629 | 1.80026e-05 | 1(Win) | true |
| simdjson (ondemand) | 974.768 | 0.128209 | 7381.46ms | 1151920 | 30 | 6.26325e+07 | 1.12699e+06 | 0.142642 | 5.20026 | 27.8414 | 5.6107 | 0.012382 | 0.0740454 | 1.17196e-05 | 2(Loss) | true |
