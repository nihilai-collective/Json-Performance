
----
### Random Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 786.078 | 0.0387967 | 1339.04ms | 5094 | 2560 | 14716.9 | 6180.07 | 0.0321828 | 6.51484 | 27.6735 | 5.49823 | 0.00784586 | 5.3755e-05 | 1.77905e-05 | 1(Win) | true |
| simdjson (ondemand) | 519.555 | 0.103411 | 1656.46ms | 5094 | 160 | 14959.1 | 9350.34 | 0.00715266 | 9.77051 | 45.4097 | 8.14664 | 0.0114571 | 5.03043e-05 | 2.57656e-05 | 2(Loss) | true |
