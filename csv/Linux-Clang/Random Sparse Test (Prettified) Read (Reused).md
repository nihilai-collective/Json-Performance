
----
### Random Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4030.42 | 0.0395492 | 9615.2ms | 676745 | 320 | 1.28344e+06 | 160131 | 0.00781258 | 1.25332 | 5.78334 | 0.961642 | 0.00358951 | 0.000837077 | 4.71005e-06 | 1(Win) | true |
| simdjson (ondemand) | 3442.21 | 0.0590363 | 5488.43ms | 676745 | 160 | 1.96035e+06 | 187494 | 0.061181 | 1.46577 | 6.45578 | 0.949055 | 0.0045005 | 0.00640782 | 1.74179e-05 | 2(Loss) | true |
