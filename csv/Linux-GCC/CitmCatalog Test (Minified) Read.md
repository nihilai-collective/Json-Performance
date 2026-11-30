
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10280.9 | 0.0591301 | 5351.32ms | 500299 | 80 | 60242.4 | 46408.5 | 0.0361864 | 0.491979 | 2.53185 | 0.173932 | 3.0132e-05 | 2.32361e-06 | 1.62403e-06 | 1(Win) | true |
| simdjson (stage-1) | 9838.28 | 0.021139 | 5563.69ms | 500299 | 1280 | 134524 | 48496.5 | 0.0442732 | 0.514779 | 2.80238 | 0.112561 | 3.15343e-05 | 4.0304e-06 | 4.66908e-07 | 2(Loss) | true |
