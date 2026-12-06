
----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10723.9 | 0.0764451 | 879.903ms | 18245 | 40 | 61.5378 | 1622.53 | 0.13732 | 0.492305 | 2.43201 | 0.291916 | 0.000124692 | 9.59167e-06 | 5.48095e-06 | 1(Win) | true |
| simdjson (ondemand) | 8958.41 | 0.0516897 | 909.279ms | 18245 | 4890 | 4928.82 | 1942.28 | 0.0231781 | 0.58401 | 2.66051 | 0.283201 | 0.000188729 | 9.84106e-06 | 1.79336e-06 | 2(Loss) | true |
