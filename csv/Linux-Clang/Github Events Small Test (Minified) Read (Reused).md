
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1456.43 | 0.213545 | 838.879ms | 1691 | 40 | 223.64 | 1107.28 | 0.157541 | 3.60112 | 12.9237 | 2.44293 | 0.000591366 | 4.43525e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1370.98 | 0.0845748 | 848.044ms | 1691 | 320 | 316.704 | 1176.28 | 0.238531 | 3.84928 | 15.1348 | 2.4997 | 0.000617238 | 8.50089e-05 | 1.66322e-05 | 2(Loss) | true |
