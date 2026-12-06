
----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 836.977 | 0.050869 | 1300.33ms | 4857 | 2560 | 20288.8 | 5534.2 | 0.118884 | 6.12807 | 26.8159 | 5.35516 | 0.00607121 | 5.23568e-05 | 5.30806e-06 | 1(Win) | true |
| simdjson (ondemand) | 233.378 | 0.16437 | 2754.9ms | 4857 | 160 | 170286 | 19847.6 | 0.0769262 | 22.1026 | 113.6 | 21.8474 | 0.0426987 | 8.23554e-05 | 6.43401e-06 | 2(Loss) | true |
