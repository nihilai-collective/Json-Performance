
----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1266.89 | 0.0297203 | 6226.98ms | 65103 | 2560 | 543086 | 49007.3 | 0.106133 | 4.00639 | 14.63 | 2.90154 | 0.0113012 | 3.27606e-05 | 2.38144e-05 | 1(Win) | true |
| simdjson (ondemand) | 593.327 | 0.0786331 | 6053.15ms | 65103 | 1280 | 8.66635e+06 | 104642 | 0.0476486 | 8.57657 | 31.4098 | 5.54469 | 0.0505309 | 3.57846e-05 | 1.68723e-05 | 2(Loss) | true |
