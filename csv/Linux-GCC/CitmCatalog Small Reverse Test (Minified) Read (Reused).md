
----
### CitmCatalog Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 804.937 | 0.0289201 | 1363.89ms | 5092 | 2560 | 7792.8 | 6032.91 | 0.00402108 | 6.44355 | 28.7369 | 5.82129 | 0.0069527 | 4.58747e-05 | 1.46523e-05 | 1(Win) | true |
| simdjson (ondemand) | 471.938 | 0.0209021 | 1795.22ms | 5092 | 4890 | 22620.1 | 10289.7 | 0.11546 | 10.8697 | 52.0987 | 10.5724 | 0.0153369 | 4.88757e-05 | 1.32531e-05 | 2(Loss) | true |
