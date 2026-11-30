
----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10673.1 | 0.0493089 | 6041.63ms | 5212421 | 640 | 3.3754e+07 | 465744 | 0.0168321 | 0.473586 | 1.94442 | 0.198816 | 0.00211679 | 0.0393814 | 4.78814e-06 | 1(Win) | true |
| simdjson (ondemand) | 10031.8 | 0.0619859 | 6398.24ms | 5212421 | 320 | 3.01896e+07 | 495519 | 0.127512 | 0.503498 | 2.19702 | 0.202777 | 0.0017986 | 0.0394566 | 2.12653e-06 | 2(Loss) | true |
