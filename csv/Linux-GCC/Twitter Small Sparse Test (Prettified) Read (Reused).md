
----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7010.57 | 0.0745876 | 769.034ms | 3770 | 4890 | 715.515 | 512.848 | 0.163267 | 0.790447 | 3.11353 | 0.364722 | 0.0007062 | 1.58392e-05 | 2.71219e-07 | 1(Win) | true |
| simdjson (ondemand) | 6716.6 | 0.144976 | 764.754ms | 3770 | 160 | 96.3597 | 535.294 | 0.0549065 | 0.823115 | 3.40345 | 0.341114 | 0.000658156 | 1.16048e-05 | 4.97347e-06 | 2(Loss) | true |
