
----
### Instruments Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3388.94 | 0.0662822 | 845.741ms | 4669 | 320 | 242.697 | 1313.89 | 0.0371172 | 1.56742 | 7.30092 | 1.31206 | 0.00149724 | 2.54337e-05 | 8.70101e-06 | 1(Win) | true |
| simdjson (ondemand) | 2622.85 | 0.154133 | 884.935ms | 4669 | 4890 | 33481.3 | 1697.66 | 0.0210053 | 2.00577 | 9.4652 | 1.54915 | 0.00281678 | 2.30384e-05 | 4.68653e-06 | 2(Loss) | true |
