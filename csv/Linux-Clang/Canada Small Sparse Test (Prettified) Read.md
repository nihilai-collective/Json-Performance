
----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 11697 | 0.128009 | 804.971ms | 11579 | 320 | 467.329 | 944.053 | 0.0486362 | 0.459489 | 2.09327 | 0.225581 | 0.000174616 | 1.53835e-05 | 6.47724e-06 | 1(Win) | true |
| simdjson (ondemand) | 10825.7 | 0.0767437 | 810.44ms | 11579 | 80 | 49.0239 | 1020.04 | 0.0159282 | 0.495006 | 2.36912 | 0.23154 | 0.000262328 | 5.3977e-06 | 0 | 2(Loss) | true |
