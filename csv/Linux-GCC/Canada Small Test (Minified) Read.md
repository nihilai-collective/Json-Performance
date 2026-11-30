
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 808.336 | 0.0470689 | 1271.45ms | 4630 | 320 | 2115.42 | 5462.47 | 0.110062 | 6.42185 | 27.9775 | 5.5743 | 0.00444789 | 8.30184e-05 | 5.26458e-05 | 1(Win) | true |
| simdjson (ondemand) | 757.619 | 0.0757748 | 1310.38ms | 4630 | 1280 | 24964.3 | 5828.15 | 0.485246 | 6.773 | 31.6374 | 5.7365 | 0.00373701 | 9.0274e-05 | 3.7122e-05 | 2(Loss) | true |
