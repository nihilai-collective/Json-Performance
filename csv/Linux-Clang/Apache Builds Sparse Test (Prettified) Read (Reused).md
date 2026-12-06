
----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3855.22 | 0.0376285 | 4331.53ms | 124597 | 640 | 86085.3 | 30821.8 | 0.0859048 | 1.3123 | 6.19406 | 1.01063 | 0.00275578 | 3.54894e-06 | 1.21642e-06 | 1(Win) | true |
| simdjson (ondemand) | 3038.12 | 0.0265515 | 5167.43ms | 124597 | 2560 | 276073 | 39111.4 | 0.377516 | 1.68131 | 6.92229 | 1.10246 | 0.00505536 | 4.37034e-06 | 1.81209e-06 | 2(Loss) | true |
