
----
### Random Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2941.66 | 0.139549 | 984.784ms | 8150 | 640 | 8700.97 | 2642.2 | 0.079957 | 1.77525 | 7.82295 | 1.39877 | 0.00177742 | 1.20782e-05 | 5.75153e-07 | 1(Win) | true |
| simdjson (ondemand) | 2477.05 | 0.0397327 | 1031.43ms | 8150 | 4890 | 7600.65 | 3137.78 | 0.120341 | 2.08106 | 9.22356 | 1.48098 | 0.00291769 | 1.43777e-05 | 3.18667e-06 | 2(Loss) | true |
