
----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13370 | 0.180701 | 753.751ms | 4669 | 80 | 28.9733 | 333.038 | 0.0488171 | 0.432285 | 1.33262 | 0.178839 | 0.000214179 | 8.0317e-06 | 2.67723e-06 | 1(Win) | true |
| simdjson (reflection) | 10682.1 | 0.182075 | 761.417ms | 4669 | 160 | 92.1621 | 416.837 | 0.129114 | 0.527511 | 1.61898 | 0.187192 | 0.000214179 | 2.94496e-05 | 1.20475e-05 | 2(Loss) | true |
| Glaze | 3879.45 | 0.15005 | 840.074ms | 4669 | 4890 | 14504 | 1147.77 | 0.0607266 | 1.36932 | 3.4365 | 0.49561 | 0.000214967 | 5.1727e-05 | 1.28332e-05 | 3(Loss) | true |
