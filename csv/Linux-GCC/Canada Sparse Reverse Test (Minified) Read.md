
----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6758.01 | 0.0772389 | 8312.23ms | 2251027 | 1280 | 7.70559e+07 | 317659 | 0.0459551 | 0.747382 | 4.35299 | 0.704868 | 0.00201602 | 0.074493 | 9.71779e-07 | 1(Win) | true |
| simdjson (ondemand) | 5849.56 | 0.121906 | 9580.01ms | 2251027 | 320 | 6.40499e+07 | 366993 | 0.0330177 | 0.867243 | 4.85425 | 0.690533 | 0.00191359 | 0.0743902 | 1.4535e-06 | 2(Loss) | true |
