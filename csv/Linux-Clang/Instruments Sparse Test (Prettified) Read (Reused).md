
----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7150.35 | 0.0175621 | 3189.76ms | 183677 | 4890 | 90513.8 | 24497.8 | 0.0484915 | 0.715541 | 3.69077 | 0.503612 | 0.000417015 | 3.16417e-06 | 1.51195e-06 | 1(Win) | true |
| simdjson (ondemand) | 6445.43 | 0.0294432 | 3452.74ms | 183677 | 2560 | 163915 | 27177.1 | 0.0599726 | 0.791137 | 3.98938 | 0.444574 | 0.00125299 | 1.99484e-06 | 4.27466e-07 | 2(Loss) | true |
