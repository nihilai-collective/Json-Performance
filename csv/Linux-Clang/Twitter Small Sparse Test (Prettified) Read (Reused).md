
----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7216.38 | 0.0470096 | 775.553ms | 3770 | 1280 | 70.2146 | 498.221 | 0.017095 | 0.758558 | 3.07109 | 0.388329 | 0.00068033 | 1.16048e-05 | 3.10842e-06 | 1(Win) | true |
| simdjson (ondemand) | 6868.92 | 0.0755694 | 775.96ms | 3770 | 4890 | 765.081 | 523.424 | 0.182715 | 0.793348 | 3.26851 | 0.340598 | 0.000310491 | 1.94193e-05 | 4.99043e-06 | 2(Loss) | true |
