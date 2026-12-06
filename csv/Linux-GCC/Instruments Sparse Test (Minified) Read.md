
----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5329.1 | 0.0469551 | 2669.89ms | 108313 | 640 | 53015.2 | 19383.3 | 0.0709435 | 0.965916 | 5.29324 | 0.807272 | 0.00088443 | 2.13502e-06 | 7.06863e-07 | 1(Win) | true |
| simdjson (ondemand) | 4560.41 | 0.0583071 | 2980.92ms | 108313 | 640 | 111629 | 22650.4 | 0.0368575 | 1.11843 | 5.9093 | 0.772844 | 0.00113613 | 2.66877e-06 | 6.05883e-07 | 2(Loss) | true |
