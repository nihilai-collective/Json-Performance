
----
### Marine IK Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1497.86 | 0.0225982 | 1975.44ms | 18245 | 4890 | 33698.1 | 11616.5 | 0.168036 | 3.44232 | 15.6578 | 3.25043 | 0.00346669 | 1.54565e-05 | 4.77482e-06 | 1(Win) | true |
| simdjson (ondemand) | 919.893 | 0.0307872 | 2714.53ms | 18245 | 2560 | 86814.8 | 18915 | 0.0396209 | 5.55764 | 27.6865 | 5.38159 | 0.00559961 | 2.627e-05 | 1.11546e-05 | 2(Loss) | true |
