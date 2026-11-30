
----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1868.32 | 0.0974308 | 5562.65ms | 94653 | 4890 | 1.08359e+07 | 48315.1 | 0.0269425 | 2.69562 | 12.6273 | 2.49345 | 0.00706337 | 2.18644e-05 | 1.4698e-05 | 1(Win) | true |
| simdjson (ondemand) | 1553.12 | 0.0199993 | 6561.75ms | 94653 | 4890 | 660694 | 58120.6 | 0.0283971 | 3.25946 | 13.6301 | 2.44773 | 0.00787602 | 2.55545e-05 | 1.86279e-05 | 2(Loss) | true |
