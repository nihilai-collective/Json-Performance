
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2948.76 | 0.0544576 | 9724.96ms | 1151920 | 1280 | 5.26857e+07 | 372548 | 0.0745806 | 1.72149 | 7.72537 | 1.3275 | 0.00736493 | 0.032506 | 4.29602e-05 | 1(Win) | true |
| simdjson (ondemand) | 2453.58 | 0.0489279 | 5796.03ms | 1151920 | 320 | 1.5357e+07 | 447736 | 0.159542 | 2.06297 | 8.47503 | 1.37011 | 0.00992383 | 0.0352434 | 2.67325e-05 | 2(Loss) | true |
