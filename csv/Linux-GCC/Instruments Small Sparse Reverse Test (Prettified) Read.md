
----
### Instruments Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4980.95 | 0.0608685 | 863.307ms | 7932 | 320 | 273.448 | 1518.69 | 0.0830616 | 1.0617 | 4.90658 | 0.810136 | 0.000992026 | 7.4855e-06 | 3.54576e-06 | 1(Win) | true |
| simdjson (ondemand) | 4142.88 | 0.0721932 | 893.398ms | 7932 | 160 | 278.017 | 1825.91 | 0.0136899 | 1.27056 | 6.12153 | 0.92877 | 0.0018635 | 1.33951e-05 | 1.5759e-06 | 2(Loss) | true |
