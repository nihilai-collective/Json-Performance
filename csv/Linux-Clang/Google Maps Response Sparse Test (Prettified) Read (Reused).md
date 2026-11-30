
----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4379.01 | 0.10195 | 1296.44ms | 25388 | 80 | 2541.97 | 5529.07 | 0.0113052 | 1.18518 | 5.58551 | 0.909564 | 0.00183059 | 1.2309e-05 | 6.40066e-06 | 1(Win) | true |
| simdjson (ondemand) | 4071.37 | 0.0899634 | 1355.07ms | 25388 | 640 | 18318.4 | 5946.87 | 0.108894 | 1.25536 | 5.88506 | 0.866039 | 0.00156139 | 1.68633e-05 | 9.41636e-06 | 2(Loss) | true |
