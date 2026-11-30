
----
### Instruments Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3279.24 | 0.0991863 | 853.187ms | 4669 | 2560 | 4643.5 | 1357.85 | 0.0490158 | 1.6065 | 7.27843 | 1.31206 | 0.00172765 | 2.97842e-05 | 4.76882e-06 | 1(Win) | true |
| simdjson (ondemand) | 2593.87 | 0.054618 | 888.666ms | 4669 | 160 | 140.651 | 1716.62 | 0.0203847 | 1.99428 | 9.4667 | 1.54851 | 0.00300787 | 1.60634e-05 | 5.35447e-06 | 2(Loss) | true |
