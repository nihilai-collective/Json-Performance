
----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3406.71 | 0.0682156 | 3071ms | 83958 | 160 | 41128.4 | 23503.2 | 0.00393579 | 1.48537 | 7.15496 | 1.19052 | 0.0024545 | 3.79654e-06 | 1.78661e-06 | 1(Win) | true |
| simdjson (ondemand) | 3011.99 | 0.0470686 | 3381.18ms | 83958 | 1280 | 200396 | 26583.3 | 0.00830596 | 1.69807 | 7.28242 | 1.16643 | 0.00331243 | 1.68983e-05 | 9.70537e-06 | 2(Loss) | true |
