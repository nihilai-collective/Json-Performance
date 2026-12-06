
----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1064.35 | 0.119366 | 913.245ms | 2158 | 640 | 3409.4 | 1933.61 | 0.0325548 | 4.94043 | 17.1321 | 3.53151 | 0.00205051 | 7.67493e-05 | 1.66532e-05 | 1(Win) | true |
| simdjson (ondemand) | 897.814 | 0.292936 | 949.837ms | 2158 | 30 | 1352.69 | 2292.27 | 0.136505 | 5.94391 | 23.7697 | 4.22104 | 0.00152919 | 9.26784e-05 | 0 | 2(Loss) | true |
