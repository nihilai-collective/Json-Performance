
----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9635.33 | 0.0472443 | 6843.73ms | 5373214 | 640 | 4.04031e+07 | 531824 | 0.419974 | 0.52569 | 2.48239 | 0.318196 | 0.0009899 | 0.0586932 | 2.71573e-06 | 1(Win) | true |
| simdjson (ondemand) | 8533.12 | 0.0521823 | 7734.57ms | 5373214 | 320 | 3.14231e+07 | 600519 | 0.0945256 | 0.59559 | 2.79824 | 0.322393 | 0.000997975 | 0.0588189 | 5.90371e-06 | 2(Loss) | true |
