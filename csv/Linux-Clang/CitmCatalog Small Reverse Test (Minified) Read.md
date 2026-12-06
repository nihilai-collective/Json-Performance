
----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 692.203 | 0.0659837 | 1173.57ms | 3223 | 1280 | 10988.5 | 4440.45 | 0.107594 | 7.50327 | 29.8917 | 6.13869 | 0.00765203 | 5.98724e-05 | 1.59983e-05 | 1(Win) | true |
| simdjson (ondemand) | 440.482 | 0.0495602 | 1422.49ms | 3223 | 1280 | 15308.8 | 6978.02 | 0.0693505 | 11.752 | 54.1254 | 10.4387 | 0.012198 | 0.000235611 | 0.00013041 | 2(Loss) | true |
