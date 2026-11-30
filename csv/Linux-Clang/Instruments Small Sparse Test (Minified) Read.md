
----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4726.6 | 0.0750039 | 806.062ms | 4669 | 4890 | 2441.34 | 942.053 | 0.00925236 | 1.13465 | 5.11501 | 0.768473 | 0.000862058 | 2.444e-05 | 1.08184e-05 | 1(Win) | true |
| simdjson (ondemand) | 4062.24 | 0.05278 | 822.883ms | 4669 | 320 | 107.104 | 1096.12 | 0.114762 | 1.31333 | 5.63547 | 0.700364 | 0.00127838 | 1.60634e-05 | 0 | 2(Loss) | true |
