
----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 955.342 | 0.0794081 | 9763ms | 360584 | 320 | 2.61442e+07 | 359955 | 0.172613 | 5.29016 | 19.8279 | 3.63924 | 0.0183779 | 3.11214e-05 | 2.02103e-05 | 1(Win) | true |
| simdjson (ondemand) | 417.394 | 0.170062 | 5337.54ms | 360584 | 80 | 1.57045e+08 | 823873 | 0.00489632 | 12.058 | 51.8269 | 8.9541 | 0.0474659 | 0.000137971 | 1.98289e-05 | 2(Loss) | true |
