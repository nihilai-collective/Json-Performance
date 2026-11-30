
----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6461.68 | 0.0429129 | 1537.73ms | 53331 | 2560 | 29206.8 | 7871.08 | 0.127144 | 0.799147 | 3.98305 | 0.655285 | 0.00169966 | 7.39778e-06 | 2.04355e-06 | 1(Win) | true |
| simdjson (ondemand) | 4281.04 | 0.0583102 | 1931.12ms | 53331 | 640 | 30713.6 | 11880.4 | 0.0812654 | 1.19688 | 5.70434 | 0.921247 | 0.00239568 | 4.24823e-06 | 7.9105e-07 | 2(Loss) | true |
