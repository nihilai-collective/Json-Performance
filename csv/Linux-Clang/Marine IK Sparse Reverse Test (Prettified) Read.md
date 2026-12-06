
----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7108.82 | 0.102844 | 6273.84ms | 7351818 | 160 | 1.64616e+08 | 986274 | 0.069097 | 0.718962 | 2.87144 | 0.436886 | 0.00246466 | 0.0634862 | 0.000242778 | 1(Win) | true |
| simdjson (ondemand) | 6077 | 0.215225 | 7364.34ms | 7351818 | 40 | 2.46637e+08 | 1.15373e+06 | 0.0933017 | 0.837835 | 4.06894 | 0.606492 | 0.000975201 | 0.0847946 | 0.000499683 | 2(Loss) | true |
