
----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2860.46 | 0.0856766 | 1124.82ms | 11812 | 320 | 3642.91 | 3938.1 | 0.112888 | 1.81837 | 9.15577 | 1.59846 | 0.00208131 | 1.32281e-05 | 7.93684e-07 | 1(Win) | true |
| simdjson (ondemand) | 2117.41 | 0.122662 | 1257.19ms | 11812 | 320 | 13627.2 | 5320.07 | 0.0259697 | 2.40186 | 10.8988 | 1.8284 | 0.00289536 | 1.29635e-05 | 3.96842e-06 | 2(Loss) | true |
