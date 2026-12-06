
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1917.12 | 0.038872 | 1010.83ms | 5839 | 4890 | 6233.96 | 2904.62 | 0.182549 | 2.69099 | 10.5487 | 1.84621 | 0.00109223 | 4.23077e-05 | 1.85271e-05 | 1(Win) | true |
| simdjson (ondemand) | 1881.67 | 0.0560178 | 1016.83ms | 5839 | 320 | 879.408 | 2959.33 | 0.000739192 | 2.72526 | 10.8375 | 1.76691 | 0.00120954 | 1.81966e-05 | 2.14078e-06 | 2(Loss) | true |
