
----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3883.35 | 0.0272667 | 3085ms | 83958 | 2560 | 80912.7 | 20618.4 | 0.0646284 | 1.30591 | 6.08052 | 0.974333 | 0.00178507 | 7.37906e-06 | 3.84772e-06 | 1(Win) | true |
| simdjson (ondemand) | 3706.26 | 0.0637183 | 3180.54ms | 83958 | 640 | 121272 | 21603.6 | 0.0391363 | 1.36732 | 6.34522 | 0.929775 | 0.00225139 | 6.86727e-06 | 2.64269e-06 | 2(Loss) | true |
