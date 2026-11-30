
----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9466.94 | 0.116747 | 1282.37ms | 53331 | 320 | 12588.7 | 5372.43 | 0.187992 | 0.538917 | 2.5845 | 0.344921 | 0.000641512 | 2.92982e-06 | 1.75789e-07 | 1(Win) | true |
| simdjson (ondemand) | 7347.51 | 0.0231862 | 1436.87ms | 53331 | 4890 | 12596.4 | 6922.13 | 0.0657951 | 0.699488 | 3.24333 | 0.385311 | 0.000967807 | 6.91365e-06 | 3.15581e-06 | 2(Loss) | true |
