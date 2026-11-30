
----
### CitmCatalog Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1709.37 | 0.0937917 | 8547.03ms | 4525120 | 30 | 1.68205e+08 | 2.52461e+06 | 0.111923 | 2.95168 | 14.9109 | 2.63884 | 0.00990353 | 0.0772074 | 0.00352179 | 1(Win) | true |
| simdjson (ondemand) | 1381.06 | 0.105271 | 5016.48ms | 4525120 | 40 | 4.32823e+08 | 3.12476e+06 | 0.165252 | 3.65379 | 16.2583 | 2.70271 | 0.0148733 | 0.0767144 | 0.00401742 | 2(Loss) | true |
