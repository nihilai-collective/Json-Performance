
----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2149.91 | 0.045158 | 930.106ms | 4390 | 640 | 494.924 | 1947.35 | 0.0125186 | 2.44723 | 10.6528 | 1.90228 | 0.00273598 | 3.98633e-05 | 8.18622e-06 | 1(Win) | true |
| simdjson (ondemand) | 1918.42 | 0.123092 | 954.361ms | 4390 | 80 | 577.29 | 2182.34 | 0.0842697 | 2.73549 | 11.703 | 1.87608 | 0.00318337 | 3.98633e-05 | 0 | 2(Loss) | true |
