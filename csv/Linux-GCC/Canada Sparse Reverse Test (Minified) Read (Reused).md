
----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5659.81 | 0.068867 | 9211.79ms | 2090234 | 640 | 3.76521e+07 | 352203 | 0.0429309 | 0.893124 | 4.62825 | 0.756367 | 0.0066154 | 0.0760683 | 2.71501e-06 | 1(Win) | true |
| simdjson (ondemand) | 5413.44 | 0.130816 | 9648.55ms | 2090234 | 160 | 3.71269e+07 | 368232 | 0.0765591 | 0.934138 | 5.10589 | 0.738321 | 0.00290332 | 0.073313 | 2.03925e-06 | 2(Loss) | true |
