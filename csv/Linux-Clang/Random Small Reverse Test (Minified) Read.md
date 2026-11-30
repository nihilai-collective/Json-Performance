
----
### Random Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 811.684 | 0.0409395 | 1304.9ms | 4926 | 2560 | 14372.8 | 5787.72 | 0.365579 | 6.33429 | 26.8396 | 5.4594 | 0.00973058 | 6.00291e-05 | 1.95075e-05 | 1(Win) | true |
| simdjson (ondemand) | 476.705 | 0.0652215 | 1708.06ms | 4926 | 1280 | 52878.7 | 9854.74 | 0.00759412 | 10.716 | 49.3053 | 8.97097 | 0.0173233 | 6.42319e-05 | 1.63355e-05 | 2(Loss) | true |
