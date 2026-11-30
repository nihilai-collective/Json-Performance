
----
### CitmCatalog Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1398.21 | 0.0307069 | 1427.42ms | 9739 | 2560 | 10651.2 | 6642.68 | 0.268716 | 3.69777 | 15.9701 | 3.15582 | 0.00325953 | 1.85706e-05 | 1.84503e-06 | 1(Win) | true |
| simdjson (ondemand) | 880.896 | 0.042625 | 1823.09ms | 9739 | 1280 | 25853.5 | 10543.6 | 0.00955942 | 5.82375 | 27.8195 | 5.54125 | 0.00811404 | 1.94129e-05 | 1.60437e-06 | 2(Loss) | true |
