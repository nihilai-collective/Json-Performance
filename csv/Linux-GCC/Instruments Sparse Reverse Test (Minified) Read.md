
----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3625.96 | 0.0172967 | 3570.99ms | 108313 | 4890 | 118727 | 28487.7 | 0.0181215 | 1.41039 | 7.83284 | 1.43241 | 0.000943267 | 3.70055e-06 | 1.42736e-06 | 1(Win) | true |
| simdjson (ondemand) | 2722.23 | 0.121695 | 4580.08ms | 108313 | 40 | 85293.3 | 37945.1 | 0.145487 | 1.89184 | 9.90255 | 1.62298 | 0.00340725 | 2.76975e-06 | 9.2325e-07 | 2(Loss) | true |
