
----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4782.51 | 0.0618585 | 805.256ms | 4669 | 2560 | 849.129 | 931.039 | 0.00499249 | 1.1216 | 5.12744 | 0.768045 | 0.000873364 | 3.51387e-05 | 7.78071e-06 | 1(Win) | true |
| simdjson (ondemand) | 4184.74 | 0.142035 | 818.477ms | 4669 | 640 | 1461.78 | 1064.03 | 0.0789191 | 1.27726 | 5.63011 | 0.696723 | 0.0016967 | 2.07486e-05 | 0 | 2(Loss) | true |
