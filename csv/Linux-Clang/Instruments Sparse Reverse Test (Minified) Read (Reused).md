
----
### Instruments Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3490.29 | 0.0577347 | 3708.16ms | 108313 | 640 | 186850 | 29595.1 | 0.17878 | 1.44918 | 7.80531 | 1.40025 | 0.00104561 | 1.74552e-06 | 3.31793e-07 | 1(Win) | true |
| simdjson (ondemand) | 2660.73 | 0.0992973 | 4642.56ms | 108313 | 320 | 475536 | 38822.1 | 0.0249875 | 1.9058 | 10.1433 | 1.54321 | 0.00273325 | 2.13502e-06 | 1.44258e-07 | 2(Loss) | true |
