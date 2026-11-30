
----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4410.05 | 0.0400172 | 816.652ms | 4604 | 4890 | 776.224 | 995.616 | 0.0562893 | 1.20795 | 6.14574 | 0.971547 | 0.000434671 | 2.47406e-05 | 2.66506e-06 | 1(Win) | true |
| simdjson (ondemand) | 3854.31 | 0.0650926 | 831.773ms | 4604 | 2560 | 1407.6 | 1139.17 | 0.172491 | 1.37694 | 6.96851 | 0.959818 | 0.000557599 | 1.71386e-05 | 2.54534e-07 | 2(Loss) | true |
