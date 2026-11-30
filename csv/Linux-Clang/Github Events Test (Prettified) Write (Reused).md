
----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15413.6 | 0.260784 | 1243.43ms | 78778 | 2560 | 413626 | 4874.19 | 0.283775 | 0.328709 | 1.12605 | 0.17755 | 2.64539e-05 | 1.62046e-05 | 8.19153e-06 | 1(Win) | true |
| Glaze | 4988.78 | 0.136982 | 2261.7ms | 78778 | 4890 | 2.08093e+06 | 15059.5 | 0.256285 | 0.991462 | 2.95713 | 0.474155 | 0.000357932 | 1.96171e-05 | 8.77151e-06 | 2(Loss) | true |
