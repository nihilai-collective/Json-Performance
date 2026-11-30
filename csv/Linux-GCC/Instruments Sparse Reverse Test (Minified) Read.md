
----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3494.73 | 0.110995 | 3687.42ms | 108313 | 1280 | 1.37769e+06 | 29557.4 | 0.0528012 | 1.44918 | 7.80067 | 1.43277 | 0.000927297 | 7.28502e-06 | 4.85428e-06 | 1(Win) | true |
| simdjson (ondemand) | 2689.64 | 0.035963 | 4568.14ms | 108313 | 640 | 122086 | 38404.9 | 0.126858 | 1.88246 | 9.8951 | 1.61946 | 0.00328484 | 1.78303e-05 | 1.27091e-05 | 2(Loss) | true |
