
----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6365.5 | 0.349515 | 829.318ms | 7932 | 30 | 517.551 | 1188.37 | 0.0448997 | 0.835893 | 3.57627 | 0.485376 | 0.000537906 | 2.10119e-05 | 4.20239e-06 | 1(Win) | true |
| simdjson (ondemand) | 6216.75 | 0.0763875 | 831.543ms | 7932 | 640 | 552.921 | 1216.8 | 0.0354539 | 0.858213 | 3.81241 | 0.432047 | 0.000964448 | 2.22595e-05 | 1.10313e-05 | 2(Loss) | true |
