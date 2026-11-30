
----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4453.85 | 0.0678036 | 2846.16ms | 83958 | 40 | 5943.16 | 17977.4 | 0.24909 | 1.13805 | 5.84254 | 0.933443 | 0.00153082 | 2.32259e-05 | 2.02482e-05 | 1(Win) | true |
| simdjson (ondemand) | 3659.88 | 0.0376349 | 3219.37ms | 83958 | 4890 | 331499 | 21877.4 | 0.202236 | 1.38677 | 6.21309 | 0.928453 | 0.00228445 | 7.52397e-06 | 3.2517e-06 | 2(Loss) | true |
