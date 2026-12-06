
----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4268.64 | 0.0489189 | 822.489ms | 4857 | 640 | 180.34 | 1085.12 | 0.00273579 | 1.23038 | 5.38172 | 0.820877 | 0.00020621 | 1.02944e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3698.05 | 0.126608 | 842.024ms | 4857 | 80 | 201.187 | 1252.55 | 0.195984 | 1.43937 | 5.93988 | 0.830348 | 0.00028567 | 1.54416e-05 | 0 | 2(Loss) | true |
