
----
### Random Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2063.49 | 0.0204347 | 5517.67ms | 409725 | 640 | 958294 | 189361 | 0.00172128 | 2.44891 | 11.5995 | 2.16073 | 0.00712822 | 8.49274e-06 | 2.89829e-06 | 1(Win) | true |
| simdjson (ondemand) | 1627.73 | 0.0395346 | 6828.16ms | 409725 | 640 | 5.76441e+06 | 240054 | 0.178002 | 3.10539 | 14.2951 | 2.37533 | 0.0085199 | 0.000245797 | 4.27802e-05 | 2(Loss) | true |
