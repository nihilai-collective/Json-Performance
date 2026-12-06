
----
### Random Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1158.45 | 0.0368427 | 1389.78ms | 8051 | 2560 | 15264.8 | 6627.86 | 0.00411985 | 4.43696 | 18.4454 | 3.65147 | 0.00541354 | 3.53217e-05 | 1.04315e-05 | 1(Win) | true |
| simdjson (ondemand) | 825.098 | 0.0321559 | 1653.7ms | 8051 | 4890 | 43784.3 | 9305.6 | 0.1017 | 6.22616 | 28.9466 | 5.12458 | 0.00665194 | 8.04686e-05 | 3.68306e-05 | 2(Loss) | true |
