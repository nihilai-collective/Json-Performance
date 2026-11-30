
----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7113.16 | 0.0317415 | 821.144ms | 7932 | 640 | 72.9247 | 1063.46 | 0.0377743 | 0.751936 | 3.41301 | 0.450202 | 0.00050468 | 9.84934e-06 | 1.96987e-06 | 1(Win) | true |
| simdjson (ondemand) | 6442.98 | 0.19819 | 832.482ms | 7932 | 80 | 433.159 | 1174.08 | 0.066053 | 0.811364 | 3.64713 | 0.394226 | 0.000661876 | 5.9884e-05 | 3.30938e-05 | 2(Loss) | true |
