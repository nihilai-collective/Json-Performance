
----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3114.54 | 0.121746 | 770.44ms | 1691 | 4890 | 1943.2 | 517.785 | 0.0564062 | 1.76786 | 6.68007 | 1.20225 | 0.000606362 | 2.81776e-05 | 8.10256e-06 | 1(Win) | true |
| simdjson (ondemand) | 2568.97 | 0.144259 | 775.748ms | 1691 | 2560 | 2099.41 | 627.748 | 0.0852606 | 2.12555 | 8.67416 | 1.43406 | 0.0015692 | 4.31974e-05 | 2.05592e-05 | 2(Loss) | true |
