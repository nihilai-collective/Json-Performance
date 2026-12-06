
----
### CitmCatalog Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1277.94 | 0.0487137 | 1182.94ms | 5839 | 2560 | 11534.5 | 4357.4 | 0.0820666 | 4.05615 | 16.5691 | 3.30887 | 0.00273652 | 2.97702e-05 | 3.14427e-06 | 1(Win) | true |
| simdjson (ondemand) | 822.32 | 0.0586501 | 1420.06ms | 5839 | 1280 | 20190.3 | 6771.7 | 0.0329157 | 6.25838 | 29.3707 | 5.54179 | 0.00676927 | 2.82315e-05 | 2.67597e-06 | 2(Loss) | true |
