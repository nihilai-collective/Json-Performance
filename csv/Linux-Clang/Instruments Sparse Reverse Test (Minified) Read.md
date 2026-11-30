
----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3344.98 | 0.0276739 | 3833.38ms | 108313 | 4890 | 357129 | 30880.7 | 0.100213 | 1.51111 | 7.99047 | 1.44892 | 0.00119178 | 7.90332e-06 | 4.42934e-06 | 1(Win) | true |
| simdjson (ondemand) | 2571.45 | 0.0365533 | 4759.54ms | 108313 | 2560 | 551946 | 40170 | 0.0117172 | 1.96517 | 10.3285 | 1.59189 | 0.00292369 | 6.32571e-06 | 3.45498e-06 | 2(Loss) | true |
