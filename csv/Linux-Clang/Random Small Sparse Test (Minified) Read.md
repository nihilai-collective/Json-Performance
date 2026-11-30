
----
### Random Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2537.26 | 0.144496 | 906.242ms | 4926 | 40 | 286.307 | 1851.53 | 0.167598 | 2.07469 | 8.75863 | 1.58222 | 0.00186764 | 6.59765e-05 | 3.55258e-05 | 1(Win) | true |
| simdjson (ondemand) | 2157.44 | 0.0837047 | 933.894ms | 4926 | 1280 | 4252.29 | 2177.49 | 0.0756462 | 2.42871 | 10.258 | 1.61652 | 0.00190412 | 0.00012101 | 6.56593e-05 | 2(Loss) | true |
