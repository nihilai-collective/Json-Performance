
----
### Github Events Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1137.96 | 0.0419385 | 5744.42ms | 53331 | 1280 | 449723 | 44694.5 | 0.146483 | 4.46508 | 17.2504 | 3.30833 | 0.0128992 | 1.64363e-05 | 5.83033e-06 | 1(Win) | true |
| simdjson (ondemand) | 529.362 | 0.0588737 | 5614.61ms | 53331 | 1280 | 4.09549e+06 | 96078.6 | 0.283554 | 9.61292 | 34.7225 | 6.98476 | 0.0611573 | 3.5773e-05 | 1.89852e-05 | 2(Loss) | true |
