
----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1533.18 | 0.0735639 | 9205.05ms | 1151920 | 160 | 4.44539e+07 | 716523 | 0.0236667 | 3.31517 | 15.9408 | 3.20103 | 0.00920127 | 0.0378788 | 2.93532e-05 | 1(Win) | true |
| simdjson (ondemand) | 936.568 | 0.0617236 | 7443.54ms | 1151920 | 160 | 8.38664e+07 | 1.17296e+06 | 0.178731 | 5.41075 | 28.3301 | 5.72819 | 0.0146169 | 0.0824278 | 3.13553e-05 | 2(Loss) | true |
