
----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9236.08 | 0.202682 | 7152.6ms | 5373214 | 30 | 3.79352e+07 | 554813 | 0.0984407 | 0.551841 | 2.47024 | 0.318199 | 0.00104461 | 0.058762 | 5.93065e-06 | 1(Win) | true |
| simdjson (ondemand) | 8660.42 | 0.083144 | 7670.67ms | 5373214 | 160 | 3.87233e+07 | 591692 | 0.0264502 | 0.586115 | 2.71674 | 0.322391 | 0.000954539 | 0.0588193 | 3.61632e-06 | 2(Loss) | true |
