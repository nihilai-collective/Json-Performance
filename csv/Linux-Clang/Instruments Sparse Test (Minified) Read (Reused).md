
----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5256.81 | 0.0334491 | 2697.84ms | 108313 | 4890 | 211249 | 19649.8 | 0.0391459 | 0.975602 | 5.33015 | 0.803726 | 0.00069662 | 3.5514e-06 | 1.22534e-06 | 1(Win) | true |
| simdjson (ondemand) | 4389.05 | 0.0621117 | 3091.33ms | 108313 | 640 | 136757 | 23534.8 | 0.00620795 | 1.16554 | 5.8987 | 0.716536 | 0.00166207 | 1.44258e-06 | 4.32774e-08 | 2(Loss) | true |
