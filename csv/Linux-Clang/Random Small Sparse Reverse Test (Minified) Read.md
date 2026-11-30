
----
### Random Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1951.27 | 0.0475273 | 958.236ms | 4926 | 4890 | 6402.53 | 2407.56 | 0.237345 | 2.68105 | 11.8084 | 2.22452 | 0.003482 | 5.25985e-05 | 2.43688e-05 | 1(Win) | true |
| simdjson (ondemand) | 1572.15 | 0.0534527 | 1014.38ms | 4926 | 2560 | 6531.01 | 2988.14 | 0.192891 | 3.31762 | 14.5932 | 2.43727 | 0.00462057 | 3.08472e-05 | 1.05467e-05 | 2(Loss) | true |
