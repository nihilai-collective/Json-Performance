
----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7171.91 | 0.0474889 | 6266.44ms | 7351818 | 320 | 6.89689e+07 | 977597 | 0.000698455 | 0.70403 | 2.87135 | 0.436869 | 0.00248562 | 0.063561 | 1.65121e-05 | 1(Win) | true |
| simdjson (ondemand) | 6221.62 | 0.0536476 | 7273.82ms | 7351818 | 40 | 1.46198e+07 | 1.12692e+06 | 0.0868587 | 0.811599 | 4.06923 | 0.606506 | 0.000792409 | 0.0847805 | 4.05682e-06 | 2(Loss) | true |
