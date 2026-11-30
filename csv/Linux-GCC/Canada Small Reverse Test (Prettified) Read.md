
----
### Canada Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1765.26 | 0.178957 | 1358.41ms | 11579 | 640 | 80205.1 | 6255.51 | 0.0763493 | 2.91816 | 13.3168 | 2.56197 | 0.00139571 | 2.90127e-05 | 1.10653e-05 | 1(Win) | true |
| simdjson (ondemand) | 1635.13 | 0.0692604 | 1405.82ms | 11579 | 1280 | 28003.7 | 6753.33 | 0.335613 | 3.14179 | 15.2948 | 2.73357 | 0.00142466 | 2.01064e-05 | 7.15196e-06 | 2(Loss) | true |
