
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2531.55 | 0.0758195 | 1414.22ms | 18245 | 2560 | 69520.9 | 6873.16 | 0.0167062 | 2.02247 | 8.60806 | 1.59562 | 0.00179082 | 1.43019e-05 | 3.89662e-06 | 1(Win) | true |
| simdjson (ondemand) | 1941.92 | 0.0399229 | 1615.97ms | 18245 | 2560 | 32757.6 | 8960.11 | 0.011611 | 2.64152 | 10.8289 | 1.84103 | 0.00301767 | 6.50007e-05 | 4.30555e-05 | 2(Loss) | true |
