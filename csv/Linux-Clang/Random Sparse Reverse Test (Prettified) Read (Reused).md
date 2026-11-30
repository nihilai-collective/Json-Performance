
----
### Random Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3054.54 | 0.103552 | 6163.98ms | 676745 | 40 | 1.91486e+06 | 211290 | 0.0460214 | 1.65437 | 7.70083 | 1.35947 | 0.00658712 | 0.00126909 | 2.77062e-06 | 1(Win) | true |
| simdjson (ondemand) | 2544.84 | 0.0375146 | 7196.8ms | 676745 | 640 | 5.7931e+06 | 253609 | 0.00859517 | 1.98752 | 9.10078 | 1.45037 | 0.005564 | 0.0066873 | 7.23361e-06 | 2(Loss) | true |
