
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3587.4 | 0.0489021 | 1272.82ms | 18245 | 160 | 900.126 | 4850.25 | 0.0249925 | 1.44844 | 6.24176 | 1.06369 | 0.000447383 | 1.13045e-05 | 2.39792e-06 | 1(Win) | true |
| simdjson (ondemand) | 2886.58 | 0.035124 | 1393.51ms | 18245 | 2560 | 11475.4 | 6027.83 | 0.0696348 | 1.79528 | 7.47798 | 1.2027 | 0.000936793 | 2.42789e-05 | 4.17495e-06 | 2(Loss) | true |
