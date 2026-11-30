
----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8421.28 | 0.0710747 | 7613.3ms | 5212421 | 320 | 5.63253e+07 | 590285 | 0.0854677 | 0.599884 | 2.52183 | 0.327128 | 0.00215273 | 0.0590728 | 1.3246e-05 | 1(Win) | true |
| simdjson (ondemand) | 8044.08 | 0.118716 | 7970.65ms | 5212421 | 320 | 1.72223e+08 | 617964 | 0.200668 | 0.627874 | 2.7744 | 0.33108 | 0.00178791 | 0.0590864 | 1.23515e-05 | 2(Loss) | true |
