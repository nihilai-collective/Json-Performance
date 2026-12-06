
----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5265.19 | 0.0533569 | 4054ms | 183677 | 1280 | 403342 | 33269.1 | 0.063382 | 0.963857 | 5.21941 | 0.879076 | 0.000857369 | 7.55827e-06 | 4.50859e-06 | 1(Win) | true |
| simdjson (ondemand) | 4119.62 | 0.014933 | 4986.56ms | 183677 | 4890 | 197151 | 42520.4 | 0.0500544 | 1.23113 | 6.40615 | 0.976018 | 0.00204828 | 2.74444e-06 | 1.27257e-06 | 2(Loss) | true |
