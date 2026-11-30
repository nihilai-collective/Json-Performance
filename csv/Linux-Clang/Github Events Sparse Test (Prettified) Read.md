
----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8573.98 | 0.110713 | 1448.97ms | 65103 | 30 | 1928.23 | 7241.33 | 0.00322235 | 0.604246 | 2.69445 | 0.355514 | 0.000617483 | 2.04804e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 7640.84 | 0.0502074 | 1543.28ms | 65103 | 1280 | 21304.2 | 8125.68 | 0.363232 | 0.675822 | 2.98751 | 0.352687 | 0.000816663 | 2.95205e-06 | 4.92009e-07 | 2(Loss) | true |
